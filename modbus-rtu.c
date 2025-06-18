#include <stdio.h>
#include <modbus.h>
#include <errno.h>


#define MODBUS_SLAVE_ID 1
#define START_ADDRESS 0xF010
#define NUM_REGISTERS 4

int main()
{
	modbus_t *ctx=NULL;
	uint16_t tab_regs[NUM_REGISTERS]={0};
	int rc;
	int i;

	ctx= modbus_new_rtu("/dev/ttyS9",460800,'N',8,1);

	if (ctx==NULL)
	{
		fprintf(stderr,"Не удалось создать контекст Модбас: %s\n",modbus_strerror(errno));
		return -1;
	}

	modbus_set_slave(ctx,MODBUS_SLAVE_ID);

	if (modbus_connect(ctx)==-1)
	{	
		fprintf(stderr,"Не удалось подключиться: %s\n",modbus_strerror(errno));
		modbus_free(ctx);
		return -1;
	}

	rc=modbus_read_registers(ctx,START_ADDRESS,NUM_REGISTERS,tab_regs);
	
	if(rc==-1) 
	{
		fprintf(stderr,"Ошибка чтения регистров: %s\n",modbus_strerror(errno));
		modbus_close(ctx);
		modbus_free(ctx);
		return -1;
	}
	
	printf("Версия прошивки правой платы: \n");

	for (i=0; i<NUM_REGISTERS;i++)
	{
		char high_byte=tab_regs[i] & 0xff;
		char low_byte=(tab_regs[i] >> 8) & 0xff;

		printf("%c%c",high_byte,low_byte);
	}
	
	printf("\n");
}
