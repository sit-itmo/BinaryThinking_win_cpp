#include <stdio.h>
#include <memory.h>

#define FULL

#ifdef SIMPLE
struct A
{
	int x;

	inline void set_label(const char* label) {}
};
#elif defined(FULL)
struct A 
{
private:
	static int counter;
	const int id = counter++;
	const char* _label = NULL;
	int x;

	void dump(const char* p_tag)
	{
		if (_label)
		{
			printf("\nA #%d: %s (%d) [%s]", id, p_tag, x, _label);
		}
		else
		{
			printf("\nA #%d: %s (%d)", id, p_tag, x);
		}
	}

public:
	inline void set_label(const char* label) { _label = label; }
	inline void set_x(int _x) { x = _x; }
	inline int get_x() const { return x; }

	A(int _x)
		: x(_x)
	{
		dump("A()");
	}

	// Default counstructor
	A() 
	{ dump("A()"); }
	
	// Copy counstructor
	A(const A& other)
		:x(other.x)
	{ dump("A(const A&)"); }
	
	// Assignment Operator
	A operator=(const A& other)
	{
		this->x = other.x;
		dump("A(operator=(const A&)");
		return *this;
	}
	
	// Destructor
	~A() 
	{ dump("~A()"); } 
};
int A::counter = 1;
#else
struct A
{
private:
	static int counter;
	const int x = 1;

	void dump(const char* p_tag)
	{
		printf("\nA #%x: %s", this, p_tag);
	}

public:
	inline void set_label(const char* label) { }

	//A() { }
	//A(const A& other)
	//	:x(other.x)
	//{
	//	
	//}
	//A operator=(const A& other)
	//{
	//	this->x = other.x;
	//	return *this;
	//}
	//~A() {}
};
int A::counter = 1;
#endif

void test_arg(A a_arg)
{
	a_arg.set_label("a_arg");
}

A test_ret()
{
	A a_local_func(8);
	a_local_func.set_label("a_local_func");
	return a_local_func;
}

int main()
{
	printf("\nLESSON4: START");
	
	A a{1};
	a.set_label("a");
	
	A b{2};
	b.set_label("b");

	A c = b; // copy constructor
	c.set_label("c");

	b = a;
	//b.operator=(a);

	b = a = c;
	//b.operator=(a.operator=(c));


	A *ptr = new A(4);
	ptr->set_label("ptr");
	delete ptr;

	test_arg(a);
	a = test_ret();

	printf("\nLESSON4: END");
	return 0;
}


#define HTTP_TCP_PORT_def 80
const int HTTP_TCP_PORT_const = 80;
static const int HTTP_TCP_PORT_const_static = 80;
enum { HTTP_TCP_PORT_enum = 80 };
struct HTTP
{
	static const int HTTP_TCP_PORT_struct_static = 80;
	const int HTTP_TCP_PORT_struct = 80;
};
