#include "raylib.h"
#include <stdio.h>
#include "application.h"
#include "utilities.h"
#include <string.h>

#define G_FONT_SIZE 15

typedef struct {
   Vector2 *items;
   int capacity;
   int count;
} Vec2List;

Font default_font;
int connect_ends = 0;

Vector2 get_text_center(const char *text){
   Vector2 text_dim = MeasureTextEx(default_font, text, G_FONT_SIZE, 1.0);

   return (Vector2){.x = text_dim.x / 2, .y = text_dim.y / 2};
}

void draw_point(Vector2 *point, int indexed, int number){
   DrawRectangleV((Vector2){point->x - 5, point->y - 5}, (Vector2){.x = 10, .y = 10}, BLUE);
   // Draw the number
   if(indexed){
      const char *num_str = temp_sprintf("%i", number);
      Vector2 text_pos = {.x = point->x - 5, .y = point->y - 5 - MeasureTextEx(default_font, num_str, G_FONT_SIZE, 1.0).y};
      DrawTextEx(default_font, num_str, text_pos, G_FONT_SIZE, 1.0, BLACK);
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

   if(connect_ends && points->count > 1){
      DrawLineV(points->items[0], points->items[points->count - 1], BLUE);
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
            ui_typed_cast(Button, button, rp->items[i]);
            draw_ui_button(button);
         break;
         case UI_None:
         case UI_End:
            assertf(0, "Unimplemented");
      }
   }
}

struct CreateSelectButtonData{
   UIElement **list;
   int size;
   int *data;
};

void create_button_callback(void *self){
   UIButton *button = (UIButton *)self;
   button->background = BLUE;
   struct CreateSelectButtonData *data = (struct CreateSelectButtonData *)button->data;
   *(data->data) = 0;
   
   for(int i = 0; i < data->size; ++i){
      ui_typed_cast(Button, btn, data->list[i]);
      btn->background = RAYWHITE;
   }
}

void select_button_callback(void *self){
   UIButton *button = (UIButton *)self;
   button->background = BLUE;
   struct CreateSelectButtonData *data = (struct CreateSelectButtonData *)button->data;
   *(data->data) = 1;
   
   for(int i = 0; i < data->size; ++i){
      ui_typed_cast(Button, btn, data->list[i]);
      btn->background = RAYWHITE;
   }
}

void connect_ends_callback(void *self){
   static Color bgs[] = {RAYWHITE, BLUE};
   UIButton *button = (UIButton *)self;
   int *data = (int *)button->data;
   *data = !(*data);
   button->background = bgs[*data];

}

UIButton *panel_add_button(Panel *panel, Color color, Rectangle box, const char *text, ui_callback_function callback){
   UIButton *button = arena_alloc(&panel->panel_arena, sizeof(UIButton));
   button->type = UI_Button;
   button->background = color;
   button->box = box;
   button->text = text;
   button->call_back = callback;

   panel->items[panel->count] = (UIElement *)button;
   panel->count++;

   return button;
}

void panel_init(Panel *panel, Rectangle bounds){
   memset(panel, 0, sizeof(Panel));
   panel->panel_arena = arena_create(PANEL_ARENA_SIZE);
   panel->bounds = bounds;
}

void panel_destroy(Panel *panel){
   arena_delete(&panel->panel_arena);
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

   default_font = LoadFontEx("/usr/share/fonts/truetype/noto/NotoMono-Regular.ttf", G_FONT_SIZE, NULL, 0);

   Vec2List points_list = {0};
   int button_selected = 0;

   Panel panel;
   panel_init(&panel, (Rectangle){.x = 1000, .y = 0, .width = 200, .height = 800});
   UIButton *create_button = panel_add_button(
      &panel,
      BLUE,
      (Rectangle){.x = 1025, .y = 25, .width = 50, .height = 25 },
      NULL,
      create_button_callback
   );

   UIButton *select_button = panel_add_button(
      &panel,
      RAYWHITE,
      (Rectangle){.x = 1100, .y = 25, .width = 50, .height = 25 },
      NULL,
      select_button_callback
   );

   // Used by the create button callback function
   struct CreateSelectButtonData *create_button_data = arena_alloc(&panel.panel_arena, sizeof(struct CreateSelectButtonData));
   create_button_data->list = arena_alloc(&panel.panel_arena, sizeof(UIElement *) * 1);
   create_button_data->list[0] = (UIElement *)select_button;
   create_button_data->size = 1;
   create_button_data->data = &button_selected;
   create_button->data = create_button_data;

   // Used by the select button callback function
   struct CreateSelectButtonData *select_button_data = arena_alloc(&panel.panel_arena, sizeof(struct CreateSelectButtonData));
   select_button_data->list = arena_alloc(&panel.panel_arena, sizeof(UIElement *) * 1);
   select_button_data->list[0] = (UIElement *)create_button;
   select_button_data->size = 1;
   select_button_data->data = &button_selected;
   select_button->data = select_button_data;

   UIButton *connected_button = panel_add_button(
      &panel,
      RAYWHITE,
      (Rectangle){.x = 1100, .y = 75, .width = 25, .height = 25 },
      NULL,
      connect_ends_callback
   );
   connected_button->data = &connect_ends;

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
               if(panel.items[i]->type == UI_Button){
                  ui_typed_cast(Button, button, panel.items[i]);
                  if(CheckCollisionPointRec(mouse_position, button->box)){
                     call_ui_callback(button);
                     break;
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

         DrawTextEx(default_font, select_text, text_pos, G_FONT_SIZE, 1.0, BLACK);
         text_pos.x += MeasureText(select_text, 20);
         DrawTextEx(default_font, position_text, text_pos, G_FONT_SIZE, 1.0, BLACK);
      }

      EndDrawing();
      //----------------------------------------------------------------------------------
      //
      temp_reset();
   }

   // De-Initialization
   //--------------------------------------------------------------------------------------
   CloseWindow();        // Close window and OpenGL context

   panel_destroy(&panel);
   return 0;
}
