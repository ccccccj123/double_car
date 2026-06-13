#include "flash.h"
uint8 flash_flag=0;
int x_data=20,y_data=21;
int number=0;
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     计算数组的大小
// 参数说明     count_1000                      遍历数组
// 参数说明     arr[]                           要遍历的数组
//            size;                            次数
// 返回参数     int                             输出1表示识别到目标，否则输出0
// 使用示例     countNonZeroElements(float arr[], int size)；
int countNonZeroElements(float arr[], int size) {
    int count_1000 = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] != 0) {
            count_1000++;
        }
    }
    return count_1000;
}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     写入flahs区域
// 参数说明     flash_flag                      检查flash区域内是否有数据
// 使用示例     write_flash()；
void write_flash() //写入flash扇区和页码的数据，放在初始化里面
{
//    flash_flag = flash_check(index_sector_num,index_page_num);
    if(flash_flag)
    {
//        flash_erase_page(index_sector_num,index_page_num);
    }
    flash_buffer_clear();
//    flash_union_buffer[0].int32_type = coordinate;
//    flash_union_buffer[1].uint8_type = coordinate_flag;
//    flash_union_buffer[2].int32_type = run_mode;


//    flash_write_page_from_buffer(index_sector_num,index_page_num);

}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     读取flahs区域
// 参数说明     flash_flag                      检查flash区域内是否有数据
// 使用示例     read_flash()；
void read_flash()//读取flash扇区和页码的数据
{
    flash_buffer_clear();
//    flash_read_page_to_buffer(index_sector_num,index_page_num);


//     coordinate = flash_union_buffer[0].int32_type;
//     coordinate_flag=flash_union_buffer[1].uint8_type;
//     run_mode = flash_union_buffer[2].int32_type;
//    for(unsigned short i=12;i<coordinate+12;i++)
//        {
//        flash_read(i);
//        }
}


/****************************
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     flash存储惯性导航的点
// 参数说明     flash_flag                      检查flash区域内是否有数据
// 使用示例     flash_sent(float lat,float lot,unsigned short i)；
void flash_sent(float lat,float lot,unsigned short i)//lat纬度lot经度
{

    flash_buffer_clear();
    flash_union_buffer[0].float_type = lat;
    flash_union_buffer[1].float_type  = lot;


    flash_erase_page(0, i);                // 擦除这一页
    flash_write_page_from_buffer(0, i);        // 向指定 Flash 扇区的页码写入缓冲区数据

}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     flash读取惯性导航的点
// 参数说明     flash_flag                      检查flash区域内是否有数据
// 使用示例     flash_read(unsigned short i)；
void flash_read(unsigned short i)
{
        flash_buffer_clear();
        flash_read_page_to_buffer(0, i);           // 将数据从 flash 读取到缓冲区
        x_coordinate[i-12] = flash_union_buffer[0].float_type;
        y_coordinate[i-12] = flash_union_buffer[1].float_type;

}
*******************/
