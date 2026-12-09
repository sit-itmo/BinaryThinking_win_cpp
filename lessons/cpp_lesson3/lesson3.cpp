#include <stdio.h>

struct A
{
	int value;
	A() { printf("\nA()"); }
	A(const A& o) : value(o.value) { printf("\nA(const A&)"); }
	~A() { printf("\n~A()"); }
	A(const A&& o) : value(o.value) { printf("\nA(const A&&)"); }

	A operator=(const A&o)
	{
		value = o.value;
		printf("\noperator=(const A&)");
		return *this;
	}
};

struct B
{
	int value;
};

struct C
{
	int value[10];
};

struct D
{
	int *p_value;
	int value_count;
};

void test_copy(C obj, C* ptr, C& ref)
{
	obj.value[0] = 2;
	ref.value[0] = 3;
	ptr->value[0] = 4;

	printf("\nobj=%ld, ptr=%ld, ref=%ld!", sizeof(obj), sizeof(ptr), sizeof(ref));
}

int test1()
{
	C C_obj;
	C *C_ptr = &C_obj;
	C &C_ref = C_obj;

	C_obj.value[0] = 1;
	C_ref.value[0] = 1;
	C_ptr->value[0] = 1;

	printf("\nC_obj=%ld, C_ptr=%ld, C_ref=%ld!", sizeof(C_obj), sizeof(C_ptr), sizeof(C_ref));

	test_copy(C_obj, &C_obj, C_obj);

	return 0;
}


A test_ret(int x)
{
	A a;
	a.value = x;
	return a;
}

int main()
{
	printf("------A _a = test_ret(9);--------");
	A _a = test_ret(9);
	printf("------test_ret(8);--------");
	test_ret(8);
	printf("------_a = test_ret(8);--------");
	_a = test_ret(8);
}