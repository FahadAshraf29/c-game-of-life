#include <stdio.h>
#include <stdlib.h>
#include "int_table.h"

/*
  Integer Table Demo

  This demo exercises the int_table module:
  - Insert integers (duplicates are ignored)
  - Remove integers
  - Search for a value
  - Iterate through values in sorted order

  Build:
    make table_demo
*/

static void print_table(void) {
  int value;
  if (firstItem(&value)) {
    do {
      printf("%d ", value);
    } while (nextItem(&value));
  }
  printf("\n");
}

int main(void) {
  int choice = 0;
  int x = 0;

  puts("== Integer Table Demo ==");
  puts("A small ordered set of integers implemented with a linked list.\n");

  while (1) {
    puts("\nMenu:");
    puts("  1) Insert");
    puts("  2) Remove");
    puts("  3) Search");
    puts("  4) Print (sorted)");
    puts("  5) Clear");
    puts("  0) Exit");
    printf("Select: ");
    if (scanf("%d", &choice) != 1) break;

    switch (choice) {
      case 1:
        printf("Value to insert: ");
        if (scanf("%d", &x) != 1) return 0;
        printf(insertItem(x) ? "Inserted.\n" : "Already present.\n");
        break;
      case 2:
        printf("Value to remove: ");
        if (scanf("%d", &x) != 1) return 0;
        printf(removeItem(x) ? "Removed.\n" : "Not found.\n");
        break;
      case 3:
        printf("Value to search: ");
        if (scanf("%d", &x) != 1) return 0;
        printf(search(x) ? "Found.\n" : "Not found.\n");
        break;
      case 4:
        print_table();
        break;
      case 5:
        clearTable();
        puts("Cleared.");
        break;
      case 0:
        clearTable();
        puts("Bye.");
        return 0;
      default:
        puts("Invalid choice.");
    }
  }

  clearTable();
  return 0;
}
