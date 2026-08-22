#define CLAY_IMPLEMENTATION

#include "clay.h"
#include "raylib/clay_renderer_raylib.c"
#include "raylib/raylib.h"
#include <stdio.h>
#include <stdlib.h>

const float ScreenWidth = 640;
const float ScreenHeight = 360;

void HandleClayErrors(Clay_ErrorData errorData) {
  printf("Error Text: %s\n", errorData.errorText.chars);
}

int main(void) {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  Clay_Raylib_Initialize((int)ScreenWidth, (int)ScreenHeight, "Test", 0);

  uint64_t clayMemorySize = Clay_MinMemorySize();
  Clay_Arena memoryArena = {.memory = malloc(clayMemorySize),
                            .capacity = clayMemorySize};
  Clay_Dimensions dimensions = {.height = ScreenHeight, .width = ScreenWidth};
  Clay_ErrorHandler clayErrorHandler = {.errorHandlerFunction =
                                            HandleClayErrors};
  Clay_Initialize(memoryArena, dimensions, clayErrorHandler);
  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(YELLOW);
    EndDrawing();
  };
  free(memoryArena.memory);
  return 0;
}