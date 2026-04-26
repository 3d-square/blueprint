#include "utilities.h"
#include <assert.h>
#include <stdio.h>
#include <stdarg.h>

#define MAX_TEMP_BUFFER_SIZE (64 * 1024)

static char   _temp_buffer[MAX_TEMP_BUFFER_SIZE] = {0};
static size_t _temp_head = 0;

void doot_assert(int cond, const char *file, int line, const char *func, const char *msg, ...){
   if(!cond){
      va_list args;
      va_start(args, msg);
      printf("%s:%d[%s] Assert(Failed): ", file, line, func);
      vprintf(msg, args);
      printf("\n");
      va_end(args);
      exit(1);
   }
}

const char *temp_sprintf(const char *fmt, ...){
   va_list args;
   va_list args2;
   va_start(args, fmt);
   va_copy(args2, args);
   char *start = _temp_buffer + _temp_head;
   int final_len = vsnprintf(NULL, 0, fmt, args) + 1;

   assertf((_temp_head + final_len) < MAX_TEMP_BUFFER_SIZE, "Ran Out of Memory Get Good Scrub (requested %d)", final_len);

   // Add length of string + 1 for null terminator
   vsprintf(start, fmt, args2);
   _temp_head += final_len;
   va_end(args);

   return start;
}

void *temp_alloc(size_t size){
   assertf((_temp_head + size) < MAX_TEMP_BUFFER_SIZE, "Ran Out of Memory Get Good Scrub (requested %zu)", size);
   void *result = (void *)(_temp_buffer + _temp_head);

   _temp_head += size;

   return result;
}

void temp_reset(){
   _temp_head = 0;
}
