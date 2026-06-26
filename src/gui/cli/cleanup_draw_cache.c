#include "../../includes/cli.h"

void cleanup_draw_cache() {
  if (cached_display_field) {
    free_field(cached_display_field, FIELD_HEIGHT);
    cached_display_field = NULL;
  }
}