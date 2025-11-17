#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "cutils.h"
#include "application.h"

int font_size = 10;

int node_id = 0;

char *gen_type_str(FLOW type){
   switch(type){
      case NODE: return "NODE_FLOW";
   }

   return NULL;
}

void print_link(FLOW_LINK *link){
   printf("FLOW_LINK{\n"
          "  from: %p(%d,%d)\n"
          "  to  : %p(%d,%d)\n"
          "}\n",
          link->from, link->from->x, link->from->y, link->to, link->to->x, link->to->y
   );
}

GEN_FLOW *create_node(char *value, int x, int y){
   int text_height = GetFontDefault().baseSize;
   int text_width = MeasureText(value, font_size);

   if(text_width < 20){
      text_width = 20;
   }

   NODE_FLOW node = {
      .type = NODE,
	   .x = x,
	   .y = y,
      .links = {},
      .num_links = 0,
      .width = text_width + 4,
      .height = text_height + 4,
      .text_width = text_width,
   };
   strcpy(node.value, value);
   GEN_FLOW *result = calloc(1, sizeof(NODE_FLOW));
   assert(result);
   memcpy(result, &node, sizeof(NODE_FLOW));
   sprintf(result->uuid, "N%d", node_id++);

   return result;
}

void free_graph(GEN_FLOW *nodes[], int num_nodes){
   for(int i = 0; i < num_nodes; ++i){
      delete_node((NODE_FLOW *)nodes[i]);
   }
}

void delete_flow(GEN_FLOW *flow){
   delete_node((NODE_FLOW *)flow);
}

void delete_node(NODE_FLOW *node){
   free(node);
}

void remove_node(GEN_FLOW *removed, GEN_FLOW *nodes[], int length){
   int index = uuid_to_index(removed->uuid, nodes, length);
   if(index == -1){
      set_global_message("Failed to remove node");
      return;
   }

   // Unlink all nodes that link to the the removed node
   for(int i = 0; i < length; ++i){
      if(nodes[i]->type == NODE){
         NODE_FLOW *node = (NODE_FLOW *)nodes[i];
         for(int j = 0; j < node->num_links; ++j){
            if(node->links[j].to == removed){
               // Remove link
               for(int k = j; k + 1 < node->num_links; ++k){
                  node->links[k] = node->links[k + 1];
               }
               node->num_links--;
            }
         }
      }else{
         UNIMPLEMENTED("Removing Node");
      }
   }

   delete_flow(removed);

   remove_index(nodes, length, index);
}

void append_node_link(NODE_FLOW *node, GEN_FLOW *next){
   if(node == NULL) return;
   FLOW_LINK link;

   if(next) link = create_link_from(node, next);
   else link = empty_link();

   if(node->num_links >= MAXLINKS){
      fprintf(stderr, "Too many links\n");
   }else{
      node->links[node->num_links] = link;
      ++node->num_links;
   }
}

FLOW_LINK _create_link_from(GEN_FLOW *from, GEN_FLOW *to){
   int text_height = GetFontDefault().baseSize;
   int midy = from->y;

   if(to->type == NODE) midy += text_height + 4;
   
   return (FLOW_LINK){from, to, to->x, midy};
}

void draw_link(FLOW_LINK *link, Color color){
   if(link->from == NULL || link->to == NULL) return;
   
   int text_height = GetFontDefault().baseSize;
   int startx = link->from->x, 
       starty = link->from->y,
       endx   = link->to->x, 
       endy   = link->to->y;
   
   if(link->from->type == NODE){
      // printf("%s(%d, %d) -> %s(%d, %d)\n", link->from->uuid, startx, starty, link->to->uuid, endx, endy);
      starty += text_height + 4;
   }

   if(starty < endy){
      // Do nothing
   }else{
      if(link->to->type == NODE){
         endy += text_height + 4;
      }
   }

   DrawLine(startx, starty, link->midx, link->midy, color);
   DrawLine(link->midx, link->midy, endx, endy, color);

   draw_directioned_arrow(endx, endy, startx, starty, endx, endy);
   // draw_directioned_arrow(link->midx, link->midy, midx, starty, link->midx, link->midy);
}

void draw_directioned_arrow(int x, int y, int startx, int starty, int endx, int endy){
   if(starty > endy){
      /* Arrow Points Up */
      DrawTriangle(
         (Vector2){x - 4, y + 4},
         (Vector2){x + 4, y + 4},
         (Vector2){x, y},
         BLACK
      );
   }else if(starty < endy){
      /* Arrow Points Down */
      DrawTriangle(
         (Vector2){x, y},
         (Vector2){x + 4, y - 4},
         (Vector2){x - 4, y - 4},
         BLACK
      );
   }else{
      if(startx < endx){
         /* Arrow Points Right */
         DrawTriangle(
            (Vector2){x, y},
            (Vector2){x - 4, y + 4},
            (Vector2){x - 4, y - 4},
            BLACK
         );
      }else{
         /* Arrow Points left*/
         DrawTriangle(
            (Vector2){x + 4, y - 4},
            (Vector2){x + 4, y + 4},
            (Vector2){x, y},
            BLACK
         );
      }
   }
}

void print_vec2(Vector2 v){
   printf("Vec2(%f, %f)\n", v.x, v.y);
}

void draw_links(FLOW_LINK *links, int num_links, Color color){
   for(int i = 0; i < num_links; ++i){
      draw_link(&links[i], color);
   }
}

void draw_node(GEN_FLOW *flow){
   ASSERT_NODE_CAST(flow, node);

   draw_links(node->links, node->num_links, BLACK);

   DrawRectangle(node->x - (node->text_width)/2, node->y, node->width, node->height, WHITE);
   DrawText(node->value, node->x - node->text_width/2 + 2, node->y + 2, font_size, BLACK);
   DrawRectangleLines(node->x - (node->text_width)/2, node->y, node->width, node->height, BLACK);
}

void draw_nodes(GEN_FLOW *nodes[], int num_nodes){
   for(int i = 0; i < num_nodes; ++i){
      if(nodes[i]->type == NODE){
         draw_node(nodes[i]);
      }else{
         UNIMPLEMENTED("Drawing Function");
      }
   }
}

GEN_FLOW *get_node_at(GEN_FLOW *nodes[], int num_nodes, int x, int y){
   for(int i = 0; i < num_nodes; ++i){
      if(nodes[i]->type == NODE){
         NODE_FLOW *node = (NODE_FLOW *)nodes[i];
         if(point_in_rect(x, y, node->x - (node->text_width)/2, node->y, node->width, node->height)){
            return nodes[i];
         }
      }else{
         UNIMPLEMENTED("NODE TYPE IN GET NODE");
      }
   }

   return NULL;
}

int int_cmp(BYTES lhs, BYTES rhs){
    return lhs.num - rhs.num;
}

int float_cmp(BYTES lhs, BYTES rhs){
   float diff = lhs.flt - rhs.flt;
   int result = 0;

   if(diff < 0.0) result = -1;
   else if(diff > 0.0) result = 1;

   return result;
}

int str_cmp(BYTES lhs, BYTES rhs){
   return strcmp((char *)lhs.ptr, (char *)rhs.ptr);
}


int uuid_to_index(char *uuid, GEN_FLOW *nodes[], int length){
   for(int i = 0; i < length; ++i){
      if(strcmp(uuid, nodes[i]->uuid) == 0) return i;
   }

   return -1;
}
