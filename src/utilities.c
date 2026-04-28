#include "utilities.h"
#include <assert.h>
#include <stdio.h>
#include <stdarg.h>

#define MAX_TEMP_BUFFER_SIZE (64 * 1024)

static char   _temp_buffer[MAX_TEMP_BUFFER_SIZE] = {0};
static Arena temp_arena = {
   .arena = _temp_buffer,
   .count = 0,
   .capacity = MAX_TEMP_BUFFER_SIZE
};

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

void *arena_aligned_alloc(Arena *arena, size_t size, unsigned int alignment){
   size_t offset = 0;
   if(arena == NULL || arena->arena == NULL || size == 0){
      return NULL;
   }

   if(alignment != 0){
      offset = (size_t)(arena->arena + arena->count) % alignment;

      if(offset != 0){
         arena->count = arena->count + offset;
      }
   }

   if(arena->capacity - arena->count < size){
      return NULL;
   }

   arena->count = arena->count + size;
   return arena->arena + (arena->count - size);
}

////////////////////////////////////////////// ARENA ALLOCATIONS ////////////////////////////////////////////////
Arena arena_create(size_t requested){
   Arena arena = {
      .capacity = requested,
      .count = 0,
      .arena = malloc(requested)
   };

   return arena;
}

void arena_delete(Arena *arena){
   free(arena->arena);
   arena->capacity = -1;
   arena->count = -1;
}

void arena_clear(Arena *arena){
   arena->count = 0;
}

void *arena_alloc(Arena *arena, size_t requested){
   return arena_aligned_alloc(arena, requested, sizeof(size_t));
}

///////////////////////////////////////////// TEMPORARY ALLOCATION //////////////////////////////////////////////

const char *temp_sprintf(const char *fmt, ...){
   va_list args;
   va_list args2;
   va_start(args, fmt);
   va_copy(args2, args);
   int final_len = vsnprintf(NULL, 0, fmt, args) + 1;

   char *start = (char *)arena_aligned_alloc(&temp_arena, final_len, sizeof(size_t));
   assertf(start != NULL, "Ran Out of Memory Get Good Scrub (requested %d)", final_len);

   // Add length of string + 1 for null terminator
   vsprintf(start, fmt, args2);
   va_end(args);

   return start;
}

void *temp_alloc(size_t size){
   void *result = arena_aligned_alloc(&temp_arena, size, sizeof(size_t));
   assertf(result != NULL, "Ran Out of Memory Get Good Scrub (requested %zu)", size);

   return result;
}

void temp_reset(){
   arena_clear(&temp_arena);
}
