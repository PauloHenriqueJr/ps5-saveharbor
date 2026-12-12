/* SPDX-License-Identifier: GPL-3.0-or-later
 * One-shot launcher registration. No access to save files or USB storage.
 */
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include "notification_icon.h"
#ifndef BACKUP_HOST_TEST
#include <ps5/kernel.h>
#endif
#define APP_NAME "SaveHarbor"
#define WEB_PORT 9056
#define logq(...) do { printf(__VA_ARGS__); putchar('\n'); fflush(stdout); } while(0)

/* SaveHarbor Media shortcut. Format reference: itsPLK/ps5-payload-manager,
 * assets/param.json and src/app_installer.c. Never register unrelated titles. */
#define MEDIA_ID "SVHB00001"
#ifdef BACKUP_HOST_TEST
#define MEDIA_ROOT "./test-app/"
#else
#define MEDIA_ROOT "/user/app/"
int sceAppInstUtilInitialize(void);
int sceAppInstUtilTerminate(void);
typedef int (*media_register_fn)(const char *, const char *, void *);
#endif
#define MEDIA_DIR MEDIA_ROOT MEDIA_ID
#define MEDIA_SYS MEDIA_DIR "/sce_sys"
#define MEDIA_PARAM MEDIA_SYS "/param.json"
#define MEDIA_ICON MEDIA_SYS "/icon0.png"

static int
media_write(const char *path, const void *data, size_t size) {
  int fd = open(path, O_WRONLY | O_CREAT | O_EXCL, 0644);
  if(fd < 0) return -1;
  const unsigned char *p = data;
  while(size) {
    ssize_t n = write(fd, p, size);
    if(n < 0 && errno == EINTR) continue;
    if(n <= 0) break;
    p += n;
    size -= (size_t)n;
  }
  int failed = size || fsync(fd);
  if(close(fd) || failed) {
    unlink(path);
    return -1;
  }
  return 0;
}

int
main(void) {
  char param[512];
  int len = snprintf(param, sizeof param,
    "{\"titleId\":\"" MEDIA_ID "\",\"applicationCategoryType\":65536,"
    "\"deeplinkUri\":\"http://127.0.0.1:%d/\","
    "\"localizedParameters\":{\"defaultLanguage\":\"en-US\","
    "\"en-US\":{\"titleName\":\"" APP_NAME "\"},"
    "\"pt-BR\":{\"titleName\":\"" APP_NAME "\"}}}", WEB_PORT);
  if(len < 0 || (size_t)len >= sizeof param) return EXIT_FAILURE;
#ifdef BACKUP_HOST_TEST
  if(mkdir("test-app", 0755) && errno != EEXIST) return EXIT_FAILURE;
#endif
  logq("Media: preparing " MEDIA_ID);
  /* Exclusive creation also protects a pre-existing folder or symlink. */
  if(mkdir(MEDIA_DIR, 0755)) {
    if(errno != EEXIST) logq("Media: cannot create shortcut directory (%d)", errno);
    else logq("Media: " MEDIA_ID " already exists, left untouched");
    return EXIT_FAILURE;
  }
  if(mkdir(MEDIA_SYS, 0755)) goto remove_dir;
  if(media_write(MEDIA_ICON, notification_icon_png, sizeof notification_icon_png)) goto remove_sys;
  if(media_write(MEDIA_PARAM, param, (size_t)len)) goto remove_icon;
#ifdef BACKUP_HOST_TEST
  int rc = getenv("TEST_MEDIA_FAIL") ? -1 : 0;
#else
  logq("Media: registering local shortcut");
  int rc = sceAppInstUtilInitialize();
  if(!rc) {
    /* Optional per-title API, as used by the Payload Manager launcher.
     * Do not make the entire backup service depend on its availability. */
    uint32_t handle;
    media_register_fn register_title = NULL;
    if(!kernel_dynlib_handle(-1, "libSceAppInstUtil.sprx", &handle))
      register_title = (media_register_fn)kernel_dynlib_resolve(-1, handle, "Wudg3Xe3heE");
    rc = register_title ? register_title(MEDIA_ID, MEDIA_ROOT, NULL) : -1;
    if(!register_title) logq("Media: per-title registration unavailable");
    sceAppInstUtilTerminate();
  }
#endif
  if(!rc) {
    logq("Media: registered " MEDIA_ID);
    return EXIT_SUCCESS;
  }
  logq("Media: registration failed (0x%08x)", (unsigned)rc);
  unlink(MEDIA_PARAM);
remove_icon:
  unlink(MEDIA_ICON);
remove_sys:
  rmdir(MEDIA_SYS);
remove_dir:
  rmdir(MEDIA_DIR);
  logq("Media: shortcut unavailable");
  return EXIT_FAILURE;
}
