/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2026-06-04 15:54:07
 * @LastEditors: ckl kailianchenxzt1314@gmail.com
 * @LastEditTime: 2026-06-11 16:17:31
 * @FilePath: \HT_CIU32 - 8p - �����ʢЭ��_Ӳ��IIC\User\app_main.c
 * @Description: ����Ĭ������,������`customMade`, ��koroFileHeader�鿴���� ��������: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "app_main.h"


static	float temperature = 0.0;
static	float humidity = 0.0;
static	uint32_t num = 0;


void Run_1sHandle(void) 	
{	

	num++;
	
	
#if HT_SLAVE_TYPE == 0
	
	GXHT3x_read_result(GXHT3x_ADDRESS,&temperature,&humidity);
		
#elif HT_SLAVE_TYPE == 1
	
	GXHT4x_read_result(GXHT4x_ADDRESS,&temperature,&humidity);
	
#endif

	/* ����ȡ������ʪ�ȸ��µ� SHT30 ������ (�����ˢ�� I2C ���ͻ�����) */
	SHT30x_UpdateData(temperature, humidity);

}

void Run_10msHandle(void)
{
	/* ÿ 10ms ��ѯ I2C ����, �յ�����ָ�������ʪ�Ȼظ� */
	SHT30x_Process();
}

void Run_500msHandle(void)
{

		IWDG_CLR();		// ι������
}


/*********************************ѭ����غ���**********************************ͷ*/

typedef struct
{
    volatile uint32_t time;    // �ж��޸ģ����� volatile
    uint32_t        DefTime;   // ����ʱ��
    void            (*Function)(void);
}WorkFunction_T;

// �����
WorkFunction_T WorkFunction[] =
{
    {0,   10,   Run_10msHandle},     /* ÿ 10ms ���� I2C �ӻ����� */
    {2,   500,  Run_500msHandle},   /* ÿ 500ms ι�� */
    {2,   1000, Run_1sHandle},      /* ÿ 1s ��ȡ��ʪ�ȴ����� */
    {0,   0,    NULL},              // �������
};


void Callback1ms(void)
{
    uint32_t i = 0;

    // ��ȫ���������� NULL ֹͣ
	for(i=0;;i++)
	{
		if(WorkFunction[i].Function == NULL)
		{
			break;
		}
		if(WorkFunction[i].time > 0)
		{
			WorkFunction[i].time --;
		}
	}
}
int32_t app_main(void)
{
    uint16_t iter = 0;

    while (1)
    {
        // ���������
		for(iter = 0;; iter++)
		{
			if(WorkFunction[iter].Function == NULL)
				break;
			if(WorkFunction[iter].time == 0)
			{
				WorkFunction[iter].Function();
				WorkFunction[iter].time = WorkFunction[iter].DefTime;
			}
		}
    }

}




