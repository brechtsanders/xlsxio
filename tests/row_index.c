#include <stdio.h>
#include "xlsxio_read.h"
#include "xlsxio_write.h"

#define CHECK(condition) do { \
  if (!(condition)) { \
    fprintf(stderr, "Line %d: %s\n", __LINE__, #condition); \
    return 1; \
  } \
} while (0)

static int check_rows (xlsxioreader reader, unsigned int flags)
{
  xlsxioreadersheet sheet = xlsxioread_sheet_open(reader, NULL, flags);
  int64_t value;
  size_t row;
  CHECK(sheet != NULL);
  CHECK(xlsxioread_sheet_last_row_index(sheet) == 0);

  // Skip the entire first row and the second cell of the second row.
  CHECK(xlsxioread_sheet_next_row(sheet));
  CHECK(xlsxioread_sheet_last_row_index(sheet) == 1);
  CHECK(xlsxioread_sheet_next_row(sheet));
  CHECK(xlsxioread_sheet_last_row_index(sheet) == 2);
  CHECK(xlsxioread_sheet_last_column_index(sheet) == 0);
  CHECK(xlsxioread_sheet_next_cell_int(sheet, &value) && value == 21);
  CHECK(xlsxioread_sheet_last_row_index(sheet) == 2);
  CHECK(xlsxioread_sheet_last_column_index(sheet) == 1);

  if (!(flags & XLSXIOREAD_SKIP_EMPTY_ROWS)) {
    CHECK(xlsxioread_sheet_next_row(sheet));
    CHECK(xlsxioread_sheet_last_row_index(sheet) == 3);
    CHECK(!xlsxioread_sheet_next_cell_int(sheet, &value));
  }
  CHECK(xlsxioread_sheet_next_row(sheet));
  CHECK(xlsxioread_sheet_last_row_index(sheet) == 4);
  CHECK(xlsxioread_sheet_next_cell_int(sheet, &value) && value == 41);
  CHECK(xlsxioread_sheet_next_cell_int(sheet, &value) && value == 42);
  CHECK(!xlsxioread_sheet_next_cell_int(sheet, &value));
  CHECK(xlsxioread_sheet_last_row_index(sheet) == 4);
  CHECK(!xlsxioread_sheet_next_row(sheet));
  CHECK(xlsxioread_sheet_last_row_index(sheet) == 4);
  xlsxioread_sheet_close(sheet);

  //The row index must also advance when no cells are requested at all.
  sheet = xlsxioread_sheet_open(reader, NULL, flags);
  CHECK(sheet != NULL);
  for (row = 1; row <= 4; row++) {
    if (row == 3 && (flags & XLSXIOREAD_SKIP_EMPTY_ROWS))
      continue;
    CHECK(xlsxioread_sheet_next_row(sheet));
    CHECK(xlsxioread_sheet_last_row_index(sheet) == row);
  }
  CHECK(!xlsxioread_sheet_next_row(sheet));
  CHECK(xlsxioread_sheet_last_row_index(sheet) == 4);
  xlsxioread_sheet_close(sheet);
  return 0;
}

int main (void)
{
  const char* filename = "test_row_index.xlsx";
  xlsxiowriter writer = xlsxiowrite_open(filename, "Data");
  xlsxioreader reader;
  int row;
  CHECK(writer != NULL);
  for (row = 1; row <= 4; row++) {
    if (row != 3) {
      xlsxiowrite_add_cell_int(writer, row * 10 + 1);
      xlsxiowrite_add_cell_int(writer, row * 10 + 2);
    }
    xlsxiowrite_next_row(writer);
  }
  CHECK(xlsxiowrite_close(writer) == 0);
  reader = xlsxioread_open(filename);
  CHECK(reader != NULL);
  CHECK(check_rows(reader, XLSXIOREAD_SKIP_NONE) == 0);
  CHECK(check_rows(reader, XLSXIOREAD_SKIP_EMPTY_ROWS) == 0);
  CHECK(check_rows(reader, XLSXIOREAD_SKIP_EMPTY_CELLS) == 0);
  CHECK(check_rows(reader, XLSXIOREAD_SKIP_ALL_EMPTY) == 0);
  xlsxioread_close(reader);
  remove(filename);
  return 0;
}
