#include "application.h"
#include "raylib.h"
#include "utilities.h"
#include <string.h>
#include <stdio.h>
#include <assert.h>

static unsigned int ui_element_sizes[] = {
   sizeof(UIElement),
   sizeof(UIButton),
   sizeof(UIElement),
};
static_assert(UIEndType == 2);

UIElement *panel_add(Panel *panel, UIElementType type, UIElementOptions opts){
   UIElement *element = arena_alloc(&panel->panel_arena, ui_element_sizes[type]);
   element->type = type;

   switch(type){
      case UINoneType:
      case UIEndType:
         printf("Unused Types");
         break;

      case UIButtonType:
         UIButton *button = (UIButton *)element;
         button->background = opts.background;
         button->box        = opts.bounds;
         button->text       = opts.text;
         button->callback   = opts.callback;        
         break;
   }

   panel->items[panel->count] = element;
   panel->count++;

   return element;
}

void panel_init(Panel *panel, Rectangle bounds){
   memset(panel, 0, sizeof(Panel));
   panel->panel_arena = arena_create(PANEL_ARENA_SIZE);
   panel->bounds = bounds;
}

void panel_destroy(Panel *panel){
   arena_delete(&panel->panel_arena);
}

