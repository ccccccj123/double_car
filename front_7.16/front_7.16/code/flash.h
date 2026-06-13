#include "zf_common_headfile.h"
#ifndef CODE_FLASH_H_
#define CODE_FLASH_H_

#define index_sector_num (0)
#define index_page_num   (11)

#define x_index_sector_num (0)
#define x_index_page_num   (8)

#define y_index_sector_num (0)
#define y_index_page_num   (9)

void write_flash(void);
void read_flash(void);
void store_point(void);
void flash_sent(float lat,float lot,unsigned short i);//latÎ³¶Èlot¾­¶È
void flash_read(unsigned short i);
int countNonZeroElements(float arr[], int size);
extern int x_data,y_data;



#endif /* CODE_FLASH_H_ */
