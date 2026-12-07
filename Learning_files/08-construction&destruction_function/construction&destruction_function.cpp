/*
回顾 lcd
设备的初始化，创建一个lcd设备类，进行创建对象并初始化这个设备，让其可以支持操作显存指针显示数据（open，mmap）
*/
#include <fcntl.h>
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

class LcdDevice {
public:
  // int lcd_p[800*480];	---液晶屏数组
  int colorbuf[800 * 480];
  int lcdfd;
  int *lcd_p;

  // 1、打开液晶屏文件/dev/fb0
  LcdDevice() {
    lcdfd = ::open("/dev/fb0", O_RDWR);
    if (lcdfd == -1) {
      printf("open lcd error\n");
    }
    // 将液晶屏文件 通过内存映射mmap的方式
    // 映射到虚拟内存空间的某一块空间上，得到这一块内存的起始地址，后续我们操作这片内存空间，就相当于直接操作液晶屏文件
    lcd_p = (int *)::mmap(
        NULL, // 你要映射的内存空间的起始地址，为NULL系统自动给你分配
        800 * 480 * 4,          // 你要映射的内存空间的大小
        PROT_READ | PROT_WRITE, // 映射的权限
        MAP_SHARED, // 1、进程共享  2、对应的文件会同步发生变化
        lcdfd,      // 映射液晶屏文件
        0           // 偏移量 ，默认为0
    );
  }

  ~LcdDevice() {

    ::munmap(lcd_p, 800 * 480 * 4);
    // 3、关闭文件
    ::close(lcdfd);
  }
};

int main() {
  LcdDevice lcd;
  return 0;
}