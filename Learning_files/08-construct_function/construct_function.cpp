/*
回顾 lcd 设备的初始化，创建一个lcd设备类，进行创建对象并初始化这个设备，让其可以支持操作显存指针显示数据（open，mmap）
*/
#include <iostream>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
class LcdDevice{

};
