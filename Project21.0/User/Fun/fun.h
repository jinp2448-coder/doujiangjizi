#ifndef  __FUN_H
#define	 __FUN_H

#include "stm32f10x.h"
#pragma pack(1)
#define MAX_ZHOU_NUM 100



typedef struct{
	unsigned char	code[3];
	unsigned char	time[5];
}ZhouOne;

typedef struct{
	int zhou_num;
	int firstFlag;
	ZhouOne zhou[MAX_ZHOU_NUM];
}StorageZhouAll;



#pragma pack()

#define TEXT_LENTH sizeof(StorageZhouAll)       /* 数组长度 */

/* SIZE表示半字长(2字节), 大小必须是2的整数倍, 如果不是的话, 强制对齐到2的整数倍 */
#define ZHOU_SIZE  (TEXT_LENTH / 2 + ((TEXT_LENTH % 2) ? 1 : 0))

void load(void);//首次验证
int compare(void);//扫码验证
void SaoMaShiBie(void);//读取扫码数字
void QuZhouRun(void);//验证出粥








#endif
