#ifndef APPLICATION_H
#define APPLICATION_H

#include "utilities.h"
#include <stdarg.h>

typedef void (*ui_callback_function)(void *self);

#define UI_BUTTON(Box, Text, Data, Callback) (UIButton){.box = (Rectangle)box, .text = Text, .data = Data, .call_back = Callback}
#define call_ui_callback(Btn) (Btn)->call_back((Btn))

#define PANEL_ARENA_SIZE (4 * 1024)

typedef enum {
   UI_None   = 0,
   UI_Button = 1,
   UI_End    = 2
} UIElementType;

typedef struct {
   UIElementType type;
   Rectangle box;
   const char *text;
   void *data;
   ui_callback_function call_back;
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


#define match_typed(Strct) switch((Strct)->type) 

#define ui_typed_cast(Type, Var, UIEle) \
   assertf((UIEle)->type == UI_##Type, "Expected type %d(UI_"#Type") instead got %d: ", UI_##Type, (UIEle)->type); \
   UI##Type *Var = ((UI##Type *)(UIEle))



#endif
