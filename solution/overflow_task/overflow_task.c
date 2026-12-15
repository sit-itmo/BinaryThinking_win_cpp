#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>


int magic(const char* p_test, int arg)
{
	printf("\nMAGIC\n");
	while (1);
	return 0;
}

int read_test(const char* p_bytes, int bytesBytes)
{
	char buf[64] = { 0 };

	printf("\nRead\n");
	sprintf(buf, "echo \"Message %d idx\"", bytesBytes);
	printf("\nCopy %s : %d\n", buf, bytesBytes);
	memcpy(p_bytes, buf, bytesBytes);
	printf("\nEnd\n");
	return 0;
}

struct test_s
{
	int x;
	int y;
	char buf[8];
	char* data_ptr;
	int data_size;
};

char* p_lable = "HELLO!";

void process_struct(struct test_s* p_t)
{
	printf("\n-----%d %d----------", p_t->x, p_t->y);
	for (int i = 0; i < p_t->data_size; i++)
	{
		printf("%02x", p_t->data_ptr[i] & 0xFF);
	}
	printf("\n---------------");
}

int read_any_test(int x, int y, const char* p_name)
{
	char buf[64] = { 0 };
	struct test_s t = { 0, 0, NULL, 0 };

	printf("\nSetup\n");
	t.x = x;
	t.y = y;
	t.data_size = x * y;
	t.data_ptr = p_lable;
	int i = 0;
	const char* ptr = p_name;
	while (*ptr)
	{
		ptr++;
		if (*ptr == 0)
		{
			break;
		}
		int a = 0;
		if (ptr[-1] >= '0' && ptr[-1] <= '9')
		{
			a = ptr[-1] - '0';
		}
		else if (ptr[-1] >= 'a' && ptr[-1] <= 'f')
		{
			a = (ptr[-1] - 'a') + 0xa;
		}
		int b = 0;
		if (ptr[0] >= '0' && ptr[0] <= '9')
		{
			b = ptr[0] - '0';
		}
		else if (ptr[0] >= 'a' && ptr[0] <= 'f')
		{
			b = (ptr[0] - 'a') + 0xa;
		}
		t.buf[i++] = a * 16 + b;
		ptr++;
	}
	process_struct(&t);
	printf("\nEnd\n");
	return 0;
}

int call_test(const char* p_test, int arg)
{
	char buf[64] = { 0 };

	printf("\nCALL Test\n");
	sprintf(buf, "echo \"Message %d idx : %s\"", arg, p_test);
	printf("\nCall %s\n", buf);
	//system(buf);
	printf("\nEnd\n");
	return 0;
}

int main(int argc, const char* argv)
{
	char buf[256] = { 0 };
	int bytes = 0, x = 0, y = 0;

	while (1)
	{
		printf("\nCommand:");
		memset(buf, 0, sizeof(buf));
		scanf("%s", buf);
		if (strcmp(buf, "proc") == 0)
		{
			printf("\nX:");
			memset(buf, 0, sizeof(buf));
			scanf("%s", buf);
			x = atoi(buf);
			printf("\nY:");
			memset(buf, 0, sizeof(buf));
			scanf("%s", buf);
			y = atoi(buf);
			printf("\ndata:");
			memset(buf, 0, sizeof(buf));
			scanf("%s", buf);
			read_any_test(x, y, buf);
		}
		else if (strcmp(buf, "read") == 0)
		{
			printf("\nBytes:");
			memset(buf, 0, sizeof(buf));
			scanf("%s", buf);
			bytes = atoi(buf);
			read_test(buf, bytes);
			printf("\n---------------");
			for (int i = 0; i < bytes; i++)
			{
				printf("%02x", buf[i] & 0xFF);
			}
			printf("\n---------------");
		}
		else if (strcmp(buf, "call") == 0)
		{
			printf("\nArg:");
			memset(buf, 0, sizeof(buf));
			scanf("%s", buf);
			x = atoi(buf);
			printf("\nData:");
			memset(buf, 0, sizeof(buf));
			scanf("%s", buf);
			call_test(buf, x);
		}
		else if (strcmp(buf, "exit") == 0)
		{
			printf("\nExit!");
			break;
		}
		else
		{
			printf("\nError command: %s", buf);
		}
	}

	return 0;
}