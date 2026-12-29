#include "overlay.h"
#include <limits.h>

static Texture2D texture;
static Vector2 anchor;
static float width = 440;
static bool visible;
static char selected[PATH_MAX];

static int compare_paths(const void* lhs, const void* rhs) {
  return strcmp(*(char* const*)lhs, *(char* const*)rhs);
}

static const char* overlay_directory(void) {
  const char* override = getenv("BOOMER_OVERLAY_DIR");
  if (override && *override) return override;

  const char* config = getenv("XDG_CONFIG_HOME");
  const char* home = getenv("HOME");
  if (config && *config == '/') return TextFormat("%s/soyboomer/overlays", config);
  if (home && *home) return TextFormat("%s/.config/soyboomer/overlays", home);
  return NULL;
}

static Vector2 read_anchor(const char* path) {
  Vector2 result = { 0.5F, 0.5F };
  FILE* file = fopen(TextFormat("%s.anchor", path), "r");
  if (!file) return result;

  float x, y;
  char extra;
  if (fscanf(file, "%f %f %c", &x, &y, &extra) == 2 && x >= 0 && x <= 1 && y >= 0 && y <= 1)
    result = (Vector2){ x, y };
  else
    TraceLog(LOG_WARNING, "Invalid anchor for %s, using center", path);
  fclose(file);
  return result;
}

// Rescan on cycle so files can be added while soyboomer is open.
static bool load_next(void) {
  const char* dir = overlay_directory();
  if (!dir) return false;
  if (!DirectoryExists(dir)) {
    TraceLog(LOG_WARNING, "Missing overlay directory: %s", dir);
    return false;
  }
  FilePathList files = LoadDirectoryFilesEx(dir, ".png", false);
  if (files.count) qsort(files.paths, files.count, sizeof(char*), compare_paths);
  unsigned start = 0;
  while (start < files.count && strcmp(files.paths[start], selected) <= 0) start++;

  bool loaded = false;
  for (unsigned i = 0; i < files.count; i++) {
    const char* path = files.paths[(start + i) % files.count];
    if (strlen(path) >= sizeof(selected)) continue;
    Texture2D next = LoadTexture(path);
    if (!IsTextureValid(next)) continue;
    if (texture.id) UnloadTexture(texture);
    texture = next;
    SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR);
    strcpy(selected, path);
    anchor = read_anchor(path);
    loaded = true;
    break;
  }
  UnloadDirectoryFiles(files);
  if (!loaded) TraceLog(LOG_WARNING, "No usable PNG overlays found");
  return loaded;
}

void overlay_toggle(bool cycle) {
  if (cycle || !texture.id) {
    if (load_next()) visible = true;
  } else {
    visible = !visible;
  }
}

bool overlay_resize(float wheel) {
  if (!visible) return false;
  width = Clamp(width + wheel * 30, 48, 2048);
  return true;
}

void overlay_draw(void) {
  if (!visible) return;
  Vector2 mouse = GetMousePosition();
  float height = width * texture.height / texture.width;
  Rectangle source = { 0, 0, texture.width, texture.height };
  Rectangle dest = { mouse.x, mouse.y, width, height };
  DrawTexturePro(texture, source, dest, (Vector2){ width * anchor.x, height * anchor.y }, 0, WHITE);
}

void overlay_reset(void) {
  if (texture.id) UnloadTexture(texture);
  texture = (Texture2D){ 0 };
  selected[0] = '\0';
  visible = false;
  width = 440;
}
