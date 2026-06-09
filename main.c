#include <stdio.h>

int main(int argc, char **argv) {
  if(argc != 2) {
    printf("its should have a file as a argument");
    return 1;
  };
  return 0;
}
