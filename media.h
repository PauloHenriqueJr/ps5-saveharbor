/* SaveHarbor Media shortcut. Format reference: itsPLK/ps5-payload-manager,
 * assets/param.json and src/app_installer.c. Never register unrelated titles. */
#define MEDIA_ID "SVHB00001"
#ifdef BACKUP_HOST_TEST
#define MEDIA_ROOT DATA_DIR "/test-app/"
#else
#define MEDIA_ROOT "/user/app/"
int sceAppInstUtilInitialize(void);
int sceAppInstUtilTerminate(void);
int sceAppInstUtilAppInstallAll(void *);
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

static void
media_install(void) {
  char param[512];
  int len = snprintf(param, sizeof param,
    "{\"titleId\":\"" MEDIA_ID "\",\"applicationCategoryType\":65536,"
    "\"deeplinkUri\":\"http://127.0.0.1:%d/\","
    "\"localizedParameters\":{\"defaultLanguage\":\"en-US\","
    "\"en-US\":{\"titleName\":\"" APP_NAME "\"},"
    "\"pt-BR\":{\"titleName\":\"" APP_NAME "\"}}}", WEB_PORT);
  if(len < 0 || (size_t)len >= sizeof param) return;
#ifdef BACKUP_HOST_TEST
  if(mkdir_p(DATA_DIR "/test-app")) return;
#endif
  /* Exclusive creation also protects a pre-existing folder or symlink. */
  if(mkdir(MEDIA_DIR, 0755)) {
    if(errno != EEXIST) logq("Media: cannot create shortcut directory (%d)", errno);
    else logq("Media: " MEDIA_ID " already exists, left untouched");
    return;
  }
  if(mkdir(MEDIA_SYS, 0755)) goto remove_dir;
  if(media_write(MEDIA_ICON, notification_icon_png, sizeof notification_icon_png)) goto remove_sys;
  if(media_write(MEDIA_PARAM, param, (size_t)len)) goto remove_icon;
#ifdef BACKUP_HOST_TEST
  int rc = getenv("TEST_MEDIA_FAIL") ? -1 : 0;
#else
  int rc = sceAppInstUtilInitialize();
  if(!rc) {
    /* Optional per-title API, as used by the Payload Manager launcher.
     * Do not make the entire backup service depend on its availability. */
    uint32_t handle;
    media_register_fn register_title = NULL;
    if(!kernel_dynlib_handle(-1, "libSceAppInstUtil.sprx", &handle))
      register_title = (media_register_fn)kernel_dynlib_resolve(-1, handle, "Wudg3Xe3heE");
    if(register_title) {
      rc = register_title(MEDIA_ID, MEDIA_ROOT, NULL);
    } else {
      logq("Media: per-title registration unavailable, falling back to sceAppInstUtilAppInstallAll");
      rc = sceAppInstUtilAppInstallAll(NULL);
    }
    sceAppInstUtilTerminate();
  }
#endif
  if(!rc) {
    logq("Media: registered " MEDIA_ID);
    return;
  }
  logq("Media: registration failed (0x%08x)", (unsigned)rc);
  unlink(MEDIA_PARAM);
remove_icon:
  unlink(MEDIA_ICON);
remove_sys:
  rmdir(MEDIA_SYS);
remove_dir:
  rmdir(MEDIA_DIR);
  logq("Media: shortcut unavailable, backup service remains active");
}
