#include <IOKit/hid/IOHIDLib.h>
#include <IOKit/IOKitLib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static unsigned mouse,pad;
static double lastMouse;
static double now(void){return clock_gettime_nsec_np(CLOCK_MONOTONIC)/1e9;}
static void detect(void *ctx,IOReturn r,void *sender,IOHIDReportType type,uint32_t rid,uint8_t *p,CFIndex n){
 if(r || type!=kIOHIDReportTypeInput)return;
 if(rid==1 && n==5 && p[0]==1){double t=now();if(t-lastMouse>0.3)mouse=0;lastMouse=t;if(mouse<3)mouse++;}
 if(rid==4 && n==30 && p[0]==4){mouse=0;pad=1;}
}
int main(int argc,char **argv){
 if(argc==2 && !strcmp(argv[1],"--test")){
  uint8_t m[5]={1}, t[30]={4};
  detect(NULL,0,NULL,0,1,m,5); detect(NULL,0,NULL,0,4,t,30);
  detect(NULL,0,NULL,0,1,m,4); detect(NULL,1,NULL,0,4,t,30);
  return !(mouse==0 && pad==1);
 }
 setbuf(stdout,NULL);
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
 double next=0;
 unsigned count=0, failures=0;
 int pending=0,seen=0;
 while(1){
  CFRunLoopRunInMode(kCFRunLoopDefaultMode,10,true);
  if(IOHIDDeviceGetService(d)==0 || !IOObjectConformsTo(IOHIDDeviceGetService(d),"VoodooI2CHIDDevice"))return 9;
  if((mouse||pad)&&!seen){puts("Receiving trackpad reports");seen=1;}
  if(pad){
    if(pending)printf("Multitouch confirmed %u\n",++count);
    pending=0;failures=0;pad=0;
  }
  if(mouse>=3 && now()>=next && now()-lastMouse<0.3){
    mouse=0;
    uint8_t set[2]={3,3};
    status=IOHIDDeviceSetReport(d,kIOHIDReportTypeFeature,3,set,2);
    pending=!status;
    if(failures<5)failures++;
    next=now()+(1u<<failures);
    if(failures==1)printf("Mode request status=%x\n",status);
  }
 }
}
