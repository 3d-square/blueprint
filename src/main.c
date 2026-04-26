#include "raylib.h"
#include <stdio.h>
#include "application.h"
#include "utilities.h"

#define G_FONT_SIZE 15

typedef struct {
   Vector2 *items;
   int capacity;
   int count;
} Vec2List;

Vector2 get_text_center(const char *text){
   Vector2 text_dim = MeasureTextEx(GetFontDefault(), text, G_FONT_SIZE, 1.0);

   return (Vector2){.x = text_dim.x / 2, .y = text_dim.y / 2};
}

void draw_point(Vector2 *point, int indexed, int number){
   DrawRectangleV((Vector2){point->x - 5, point->y - 5}, (Vector2){.x = 10, .y = 10}, BLUE);
   // Draw the number
   if(indexed){
      const char *num_str = temp_sprintf("%i", number);
      Vector2 text_pos = {.x = point->x - 5, .y = point->y - 5 - MeasureTextEx(GetFontDefault(), num_str, G_FONT_SIZE, 1.0).y};
      DrawTextEx(GetFontDefault(), num_str, text_pos, G_FONT_SIZE, 1.0, BLACK);
   }
}

void draw_connected_points(Vec2List *points){
   Vector2 *prev = NULL;
   int i = 0;
   da_foreach(Vector2, vec, points){
      if(prev){
         DrawLineV(*prev, *vec, BLUE);
      }
      draw_point(vec, 1, i);
      prev = vec;
      i++;
   }
}

void draw_ui_button(UIButton *button){
   DrawRectangleRec(button->box, button->background);
   DrawRectangleLinesEx(button->box, 2.0, BLACK);
}

void draw_right_panel(Panel *rp){
   for(int i = 0; i < rp->count; ++i){
      match_typed(rp->items[i]){
         case UI_Button:
            ui_typed_cast(Button, button, &rp->items[i]);
            draw_ui_button(button);
         break;
         case UI_None:
         case UI_End:
            assertf(0, "Unimplemented");
      }
   }
}

void create_button_callback(void *self){
   UIButton *button = (UIButton *)self;
   button->background = BLUE;
   *((int *)button->data) = 0;
}

void select_button_callback(void *self){
   UIButton *button = (UIButton *)self;
   button->background = BLUE;
   *((int *)button->data) = 1;
}

UIButton ui_button(Rectangle box, const char *text, void *data, ui_callback_function callback){
   return (UIButton){
      .box = box,
      .text = text,
      .data = data,
      .call_back = callback
   };
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
   // Initialization
   //--------------------------------------------------------------------------------------
   const int screenWidth = 1200;
   const int screenHeight = 800;

   InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

   Font default_font = LoadFontEx("/usr/share/fonts/truetype/noto/NotoMono-Regular.ttf", G_FONT_SIZE, NULL, 0);
   SetFontDefault(default_font);

   SetTargetFPS(60);
   Vec2List points_list = {0};
   int button_selected = 0;

   Panel panel = {
      .bounds = (Rectangle){.x = 1000, .y = 0, .width = 200, .height = 800},
      .items = {
         make_ui_element(Button, 
            ui_button(
               (Rectangle){.x = 1025, .y = 25, .width = 50, .height = 25 },
               NULL,
               &button_selected,
               create_button_callback
            )
         ),
         make_ui_element(Button,
            ui_button(
               (Rectangle){.x = 1100, .y = 25, .width = 50, .height = 25 },
               NULL,
               &button_selected,
               select_button_callback
            )
         )
      },
      .count = 2
   };

   int selected_edge_index = -1;

   while (!WindowShouldClose())
   {
      if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
         Vector2 mouse_position = GetMousePosition();
         // Clicked on the design section
         if(mouse_position.x < 1000){
            if(button_selected == 0){
               da_append(&points_list, mouse_position);
            }else if(button_selected == 1){
               int i = 0;
               selected_edge_index = -1;
               da_foreach(Vector2, point, &points_list){
                  if(CheckCollisionPointRec(mouse_position, (Rectangle){point->x - 5, point->y - 5, .width = 10, .height = 10})){
                     selected_edge_index = i;
                     break;
                  }
                  i += 1;
               }
            }
         }else{
            for(int i = 0; i < panel.count; ++i){
               if(panel.items[i].type == UI_Button){
                  panel.items[i].as.Button.background = RAYWHITE;
                  if(CheckCollisionPointRec(mouse_position, panel.items[i].as.Button.box)){
                     call_ui_callback(&(panel.items[i].as.Button));
                  }
               }
            }
         }
      }


      // Draw
      //----------------------------------------------------------------------------------
      BeginDrawing();

      ClearBackground(RAYWHITE);
      
      draw_connected_points(&points_list);

      draw_right_panel(&panel);

      if(selected_edge_index != -1){
         Vector2 *selected_point = &points_list.items[selected_edge_index];
         Vector2 text_pos = {.x = 1025, .y = 100};

         const char *select_text = temp_sprintf("%d: ", selected_edge_index);
         const char *position_text = temp_sprintf("(%.0f, %.0f)", selected_point->x, selected_point->y);

         DrawTextEx(GetFontDefault(), select_text, text_pos, G_FONT_SIZE, 1.0, BLACK);
         text_pos.x += MeasureText(select_text, 20);
         DrawTextEx(GetFontDefault(), position_text, text_pos, G_FONT_SIZE, 1.0, BLACK);
      }

      EndDrawing();
      //----------------------------------------------------------------------------------
      //
      temp_reset();
   }

   // De-Initialization
   //--------------------------------------------------------------------------------------
   CloseWindow();        // Close window and OpenGL context
                         //--------------------------------------------------------------------------------------

   return 0;
}
