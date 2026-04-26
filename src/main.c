#include "raylib.h"
#include <stdio.h>
#include "application.h"
#include "utilities.h"

typedef struct {
   Vector2 *items;
   int capacity;
   int count;
} Vec2List;

Vector2 get_text_center(const char *text){
   Vector2 text_dim = MeasureTextEx(GetFontDefault(), text, 20, 1.0);

   return (Vector2){.x = text_dim.x / 2, .y = text_dim.y / 2};
}

void draw_numbered_point(Vector2 *point, int number){
   DrawRectangleV((Vector2){point->x - 5, point->y - 5}, (Vector2){.x = 10, .y = 10}, BLUE);
   // Draw the number
   const char *num_str = temp_sprintf("%i", number);
   Vector2 text_pos = {.x = point->x - 5, .y = point->y - 5 - MeasureTextEx(GetFontDefault(), num_str, 20, 1.0).y};
   DrawTextEx(GetFontDefault(), num_str, text_pos, 20, 1.0, BLACK);
}

void draw_connected_points(Vec2List *points){
   Vector2 *prev = NULL;
   int i = 0;
   da_foreach(Vector2, vec, points){
      if(prev){
         DrawLineV(*prev, *vec, BLUE);
      }
      draw_numbered_point(vec, i);
      prev = vec;
      i++;
   }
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

   SetTargetFPS(60);
   Vec2List points_list = {0};

   Rectangle create_radio_button = {.x = 1025, .y = 25, .width = 50, .height = 25 };
   Rectangle select_radio_button = {.x = 1100, .y = 25, .width = 50, .height = 25 };
   int button_selected = 0;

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
            if(CheckCollisionPointRec(mouse_position, create_radio_button)){
               button_selected = 0;
            }else if(CheckCollisionPointRec(mouse_position, select_radio_button)){
               button_selected = 1;
            }
         }
      }


      // Draw
      //----------------------------------------------------------------------------------
      BeginDrawing();

      ClearBackground(RAYWHITE);
      
      draw_connected_points(&points_list);

      if(button_selected == 0){
         DrawRectangleRec(create_radio_button, BLUE);
      }else{
         DrawRectangleRec(select_radio_button, BLUE);
      }
      DrawRectangleLinesEx(create_radio_button, 2.0, BLACK);
      DrawRectangleLinesEx(select_radio_button, 2.0, BLACK);

      if(selected_edge_index != -1){
         Vector2 *selected_point = &points_list.items[selected_edge_index];
         Vector2 text_pos = {.x = 1025, .y = 100};

         const char *select_text = temp_sprintf("%d: ", selected_edge_index);
         const char *position_text = temp_sprintf("(%.0f, %.0f)", selected_point->x, selected_point->y);

         DrawTextEx(GetFontDefault(), select_text, text_pos, 20, 1.0, BLACK);
         text_pos.x += MeasureText(select_text, 20);
         DrawTextEx(GetFontDefault(), position_text, text_pos, 20, 1.0, BLACK);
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
