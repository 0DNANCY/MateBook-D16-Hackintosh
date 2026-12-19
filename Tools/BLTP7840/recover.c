#include <IOKit/hid/IOHIDLib.h>
#include <IOKit/IOKitLib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned mouse,pad;
static void detect(void *ctx,IOReturn r,void *sender,IOHIDReportType type,uint32_t rid,uint8_t *p,CFIndex n){
 if(r || type!=kIOHIDReportTypeInput)return;
 if(rid==1 && n==5 && p[0]==1)mouse++;
 if(rid==4 && n==30 && p[0]==4)pad++;
}
int main(int argc,char **argv){
 if(argc==2 && !strcmp(argv[1],"--test")){
  uint8_t m[5]={1}, t[30]={4};
  detect(NULL,0,NULL,0,1,m,5); detect(NULL,0,NULL,0,4,t,30);
  detect(NULL,0,NULL,0,1,m,4); detect(NULL,1,NULL,0,4,t,30);
  return !(mouse==1 && pad==1);
 }
 io_service_t service=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("VoodooI2CHIDDevice"));
 if(!service)return 2;
 IOHIDDeviceRef d=IOHIDDeviceCreate(kCFAllocatorDefault,service);IOObjectRelease(service);
 if(!d)return 3;
 int v=0,p=0; CFNumberRef vid=IOHIDDeviceGetProperty(d,CFSTR("VendorID")),pid=IOHIDDeviceGetProperty(d,CFSTR("ProductID")); if(!vid||!pid||!CFNumberGetValue(vid,kCFNumberIntType,&v)||!CFNumberGetValue(pid,kCFNumberIntType,&p)||v!=0x347d||p!=0x7840)return 4;
 IOReturn status=IOHIDDeviceOpen(d,kIOHIDOptionsTypeNone);
 printf("open=%x\n",status);if(status)return 5;
 uint8_t buf[64]={0};
 IOHIDDeviceRegisterInputReportCallback(d,buf,sizeof(buf),detect,NULL);
 IOHIDDeviceScheduleWithRunLoop(d,CFRunLoopGetCurrent(),kCFRunLoopDefaultMode);
 int sent=0;
 for(int i=0;i<120 && !pad;i++){
  CFRunLoopRunInMode(kCFRunLoopDefaultMode,0.1,false);
  if(mouse>=3 && !pad && !sent){
   uint8_t set[2]={3,3};
   status=IOHIDDeviceSetReport(d,kIOHIDReportTypeFeature,3,set,2);
   if(status){fprintf(stderr,"切换失败 %x\n",status);break;}
   sent=1;
   puts("已发送一次恢复请求，请继续滑动。");fflush(stdout);
   i=0;
  }
 }
 IOHIDDeviceUnscheduleFromRunLoop(d,CFRunLoopGetCurrent(),kCFRunLoopDefaultMode);
 IOHIDDeviceClose(d,0);CFRelease(d);
 if(pad)puts(sent?"已确认恢复多点触控报告。":"已在多点触控模式，未修改。");
 else puts("没有收到多点报告，无法确认恢复。");
 return status?8:(pad?0:7);
}
