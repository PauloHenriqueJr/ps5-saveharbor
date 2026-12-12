/* SaveHarbor Media shortcut. Format reference: itsPLK/ps5-payload-manager,
 * assets/param.json and src/app_installer.c. */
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
media_file_matches(const char *path, const void *data, size_t size) {
  struct stat st;
  if(stat(path, &st) || !S_ISREG(st.st_mode) || (size_t)st.st_size != size)
    return 0;
  int fd = open(path, O_RDONLY);
  if(fd < 0) return 0;
  unsigned char *buf = malloc(size ? size : 1);
  if(!buf) { close(fd); return 0; }
  size_t off = 0;
  while(off < size) {
    ssize_t n = read(fd, buf + off, size - off);
    if(n < 0 && errno == EINTR) continue;
    if(n <= 0) break;
    off += (size_t)n;
  }
  close(fd);
  int same = (off == size) && memcmp(buf, data, size) == 0;
  free(buf);
  return same;
}

static int
media_write_atomic(const char *path, const void *data, size_t size) {
  char tmp[PATH_MAX];
  if(snprintf(tmp, sizeof tmp, "%s.part", path) >= (int)sizeof tmp) return -1;
  int fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC, 0644);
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
  if(close(fd) || failed || rename(tmp, path)) {
    unlink(tmp);
    return -1;
  }
  return 0;
}

static int
media_install_ex(int force) {
  char param[512];
  int len = snprintf(param, sizeof param,
    "{\"titleId\":\"" MEDIA_ID "\",\"applicationCategoryType\":65536,"
    "\"deeplinkUri\":\"http://127.0.0.1:%d/\","
    "\"localizedParameters\":{\"defaultLanguage\":\"en-US\","
    "\"en-US\":{\"titleName\":\"" APP_NAME "\"},"
    "\"pt-BR\":{\"titleName\":\"" APP_NAME "\"}}}", WEB_PORT);
  if(len < 0 || (size_t)len >= sizeof param) return -1;
#ifdef BACKUP_HOST_TEST
  if(mkdir_p(DATA_DIR "/test-app")) return -1;
#endif
  struct stat st;
  int existed = (stat(MEDIA_DIR, &st) == 0);
  if(existed && !force) {
    if(media_file_matches(MEDIA_ICON, notification_icon_png, sizeof notification_icon_png) &&
       media_file_matches(MEDIA_PARAM, param, (size_t)len)) {
      logq("Media: " MEDIA_ID " already exists, left untouched");
      return 0;
    }
    logq("Media: updating existing " MEDIA_ID);
  }
  if(!existed) {
    if(mkdir(MEDIA_DIR, 0755)) {
      logq("Media: cannot create shortcut directory (%d)", errno);
      return -1;
    }
  }
  if(mkdir(MEDIA_SYS, 0755) && errno != EEXIST) {
    if(!existed) rmdir(MEDIA_DIR);
    return -1;
  }
  if(media_write_atomic(MEDIA_ICON, notification_icon_png, sizeof notification_icon_png)) {
    if(!existed) { rmdir(MEDIA_SYS); rmdir(MEDIA_DIR); }
    return -1;
  }
  if(media_write_atomic(MEDIA_PARAM, param, (size_t)len)) {
    if(!existed) { unlink(MEDIA_ICON); rmdir(MEDIA_SYS); rmdir(MEDIA_DIR); }
    return -1;
  }
#ifdef BACKUP_HOST_TEST
  int rc = getenv("TEST_MEDIA_FAIL") ? -1 : 0;
#else
  int rc = sceAppInstUtilInitialize();
  if(!rc) {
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
    return 0;
  }
  logq("Media: registration failed (0x%08x)", (unsigned)rc);
  if(!existed) {
    unlink(MEDIA_PARAM);
    unlink(MEDIA_ICON);
    rmdir(MEDIA_SYS);
    rmdir(MEDIA_DIR);
  }
  logq("Media: shortcut unavailable, backup service remains active");
  return -1;
}

static void
media_install(void) {
  media_install_ex(0);
}

static int
media_reinstall(void) {
  return media_install_ex(1);
}
