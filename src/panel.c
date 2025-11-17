#include "raylib.h"
#include "cutils.h"
#include "ui.h"
#include "application.h"
#include <string.h>
#include <stdio.h>

#define MAXCOORDLEN 9

struct node_panel{
   int x, y;
   int width, height;
   char midpoints[MAXLINKS][13];
   int mpl;
   int focus;
   NODE_FLOW *node;
   BUTTON del_links[MAXLINKS]; // Delete link
   BUTTON del_node; // Delete node
} node_panel;

int text_height;

void init_panels(){
   int x = screenWidth - 200;
   int y_offset = 50;
   int height = screenHeight - 50;
   
   node_panel = (struct node_panel){
      .x = x,
      .y = 50,
      .width = 200,
      .height = height,
      .mpl = 0,
      .focus = 0,
      .node = NULL,
      .del_links = {},
      .del_node = create_button(x, screenHeight - 25, 200, 25, "Delete Node", 15, WHITE, CENTER_JUSTIFY)
   };

   for(int i = 0; i < MAXLINKS; ++i){
      node_panel.del_links[i] = create_button(x + 7, y_offset + 75 + (i * 60), 15, 15, "X", 15, WHITE, CENTER_JUSTIFY);
   }

   text_height = GetFontDefault().baseSize;
}

static char title_str[32];
static char buffer[128];
static int title_width = 0;

void show_node_flow(){
   if(node_panel.node == NULL) return;
   // init all the local variables
   int x = node_panel.x;
   int y = node_panel.y;
   int text_height = GetFontDefault().baseSize;

   DrawRectangle(x, y, node_panel.width, node_panel.height, DARKGRAY);
   DrawRectangleLines(x, y, node_panel.width, node_panel.height, BLACK);

   // Draw coordinates of the Node being viewed
   DrawText(title_str, x + (node_panel.width / 2) - (title_width / 2), y + 5, 20, WHITE);
   sprintf(buffer, "(%d, %d)", node_panel.node->x, node_panel.node->y);
   DrawText(buffer, x + 100 - MeasureText(buffer, 15)/2, y + 35, 15, WHITE);

   // one for each link
   for(int i = 0; i < node_panel.node->num_links; ++i){
      DrawRectangleLines(x + 13, y + 100 + (i * 30), 100, text_height + 8, BLACK);
      DrawText(node_panel.midpoints[i], x + 17, y + 105 + (i * 30), 10, WHITE); // Coords
      sprintf(buffer, "Set: %s (%d, %d)", node_panel.node->links[i].to->uuid, node_panel.node->links[i].to->x, node_panel.node->links[i].to->y);
      DrawText(buffer, x + 25, y + 75 + (i * 30), 15, WHITE);
      draw_button(&node_panel.del_links[i]);
      y += 30;
   }

   draw_button(&node_panel.del_node); // One for each link
}

void do_coordinate_enter(char *text, int *x_o, int *y_o){
   int x, y;
   if(IsKeyPressed(KEY_ENTER)){
      if(str_to_coord(text, &x, &y)){
         *x_o = x;
         *y_o = y;
      }else{
         
      }
   }
}

void clear_node_panel(){
   node_panel.node = NULL;
   memset(node_panel.midpoints, 0, sizeof(node_panel.midpoints));
   node_panel.focus = 0;
}

void reset_node_panel(){
   if(node_panel.node == NULL) return;

   for(int i = 0; i < node_panel.node->num_links; ++i){
      sprintf(node_panel.midpoints[i], "%d,%d", node_panel.node->links[i].midx, node_panel.node->links[i].midy);
   }
   sprintf(title_str, "Node: %s", node_panel.node->uuid);
   title_width = MeasureText(title_str, 20);
}

void update_panel(GEN_FLOW *nodes[], int *length){
   if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
      GEN_FLOW *node = get_node_at(nodes, *length, mouse_position.x, mouse_position.y);
      if(node != NULL){
         if(node->type == NODE){
            node_panel.node = (NODE_FLOW *)node;

            reset_node_panel();

            node_panel.focus = 1;

            set_global_message("Node Info");
         }
      }
   }

   if(node_panel.focus == 1){
      update_node_panel(nodes, length);
   }
}

int update_node_panel(GEN_FLOW *nodes[], int *length){
   if(node_panel.node == NULL) return MAIN_FOCUS;
   if(node_panel.focus == 0) return MAIN_FOCUS;

   // Mouse on panel
   if(is_mouse_collision(node_panel.x, node_panel.y, node_panel.width, node_panel.height) && node_panel.focus == 1){
      if(button_activate(&node_panel.del_node, MOUSE_BUTTON_LEFT)){
         remove_node((GEN_FLOW *)node_panel.node, nodes, *length); 
         *length = *length - 1;
         node_panel.node = NULL;
         set_global_message("Node Deleted");
      }else{
         for(int i = 0; i < node_panel.node->num_links; ++i){
            if(button_activate(&node_panel.del_links[i], MOUSE_BUTTON_LEFT)){
               // Shift the array down (delete the node)
               for(int j = i; j + 1 < node_panel.node->num_links; ++j){
                  node_panel.node->links[j] = node_panel.node->links[j + 1];
               }
               node_panel.node->num_links--;

               reset_node_panel();
               break;
            }else if(is_mouse_collision(node_panel.x + 13, node_panel.y + 100 + (i * 60), 100, text_height + 8)){
               update_text_field(node_panel.midpoints[i], 9);
               do_coordinate_enter(node_panel.midpoints[i], &node_panel.node->links[i].midx, &node_panel.node->links[i].midy);
            }
         }
      }
      
      return NODE_PANEL_FOCUS;
   }

   return MAIN_FOCUS;
}
