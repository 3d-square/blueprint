#ifndef APPLICATION_H
#define APPLICATION_H

#include "utilities.h"
#include "raylib.h"
#include <stdarg.h>

typedef void (*ui_callback_function)(void *self);

#define call_ui_callback(Btn) (Btn)->callback((Btn))

#define PANEL_ARENA_SIZE (4 * 1024)

typedef enum {
   UINoneType   = 0,
   UIButtonType = 1,
   UIEndType    = 2
} UIElementType;

typedef struct {
   UIElementType type;
   Rectangle box;
   const char *text;
   void *data;
   ui_callback_function callback;
   Color background;
} UIButton;

typedef struct {
   UIElementType type;
} UIElement;

typedef struct {
   Rectangle bounds;
   Arena panel_arena;
   UIElement *items[256];
   int count;
} Panel;

typedef struct {
   Rectangle bounds;

   Color background;

   const char *text;
   void *data;

   ui_callback_function callback;
} UIElementOptions;

UIElement *panel_add(Panel *panel, UIElementType type, UIElementOptions opts);
void panel_init(Panel *panel, Rectangle bounds);
void panel_destroy(Panel *panel);

#define panel_add_element(Panel, Typ, ...) ((Typ *)panel_add((Panel), (Typ##Type), (UIElementOptions){__VA_ARGS__}))

#endif
