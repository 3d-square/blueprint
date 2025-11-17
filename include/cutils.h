#pragma once
#include <stddef.h>

#define remove_index(array, length, index)\
for(int _i = index; _i < length - 1; ++_i){\
   array[_i] = array[_i + 1];\
}\

#define UNIMPLEMENTED(msg) fprintf(stderr, "Unimplemented functionality(" msg ") at %s:%s:%d\n", __FILE__, __func__, __LINE__)

// x, y marks the top left corner of the rectangle

#undef max
#define max(a, b) (a) > (b) ? (a) : (b) 


int point_in_rect(int x, int y, int rx, int ry, int rw, int rh);

int is_mouse_collision(int rx, int ry, int rw, int rh);

int str_to_coord(char *str, int *x, int *y);

int str2i(char *str, int *);

int update_text_field(char *text, int length);

void *assert_alloc(size_t size);
