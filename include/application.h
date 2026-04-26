#ifndef APPLICATION_H
#define APPLICATION_H

#include "utilities.h"
#include <stdarg.h>

typedef void (*ui_callback_function)(void *self);

typedef struct {
   Rectangle box;
   const char *text;
   void *data;
   ui_callback_function call_back;
   Color background;
} UIButton;

#define UI_BUTTON(Box, Text, Data, Callback) (UIButton){.box = (Rectangle)box, .text = Text, .data = Data, .call_back = Callback}
#define call_ui_callback(Btn) (Btn)->call_back((Btn))

typedef enum {
   UI_None   = 0,
   UI_Button = 1,
   UI_End    = 2
} UIElementType;

typedef union {
   UIButton Button;
   static_assert(UI_End == 2);
} UIUnion;

#define make_ui_element(Type, Elm) \
   (UIElement){ .type = UI_##Type, .as = (UIUnion){ .Type = Elm}}

typedef struct {
   UIElementType type;
   UIUnion as;
} UIElement;

typedef struct {
   Rectangle bounds;
   UIElement items[256];
   int count;
} Panel;


#define match_typed(Strct) switch((Strct).type) 

#define ui_typed_cast(Type, Var, UIEle) \
   assertf((UIEle)->type == UI_##Type, "Expected type %d(UI_"#Type") instead got %d: ", UI_##Type, (UIEle)->type); \
   UI##Type *Var = &((UIEle)->as.Type)



#endif
