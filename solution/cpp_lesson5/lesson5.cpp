#include <stdio.h>
#include <memory.h>


namespace XXX
{
	struct AA
	{
		//

	public:
		struct BB
		{
			enum { OOO = 10 };
			//....

		};
	};
}

using namespace XXX;
int y = AA::BB::OOO;

struct A
{

#pragma region TRACING
private:
	static int counter;
	const int id = counter++;
	const char* _label = NULL;
	void dump(const char* p_tag)
	{
		if (_label)
		{
			printf("\nA #%d: %s (0x%llx,%d) [%s]", id, p_tag, _pBuffer, _BufferSize, _label);
		}
		else
		{
			printf("\nA #%d: %s (0x%llx,%d)", id, p_tag, _pBuffer, _BufferSize);
		}
	}
public:
	inline void set_label(const char* label) { _label = label; }
#pragma endregion TRACING

private:
	char* _pBuffer = nullptr;
	int _BufferSize = 0;

	void release()
	{
		if (_pBuffer != nullptr)
		{
			dump("release()");
			delete[] _pBuffer;
		}
		_BufferSize = 0;
	}

	void allocate(int _size)
	{
		_pBuffer = new char[_size];
		_BufferSize = _size;
		dump("allocate(int)");
	}

	void move_Buffer(A& other)
	{
		dump("move_Buffer()");
		_BufferSize = other._BufferSize;
		_pBuffer = other._pBuffer;
		other._BufferSize = 0;
		other._pBuffer = nullptr;
	}

public:
	void set_Buffer(int bufSize, const char* p_buf=nullptr)
	{ 
		release();
		allocate(bufSize);
		if (p_buf)
		{
			memcpy(_pBuffer, p_buf, bufSize);
		}
	}
	inline const char* get_pBuffer() const { return _pBuffer; }
	inline int get_BufferSize() const { return _BufferSize; }

	A(int _size)
	{
		dump("A(int)");
		set_Buffer(_size);
	}
	A(int _size, const char *p_buf)
	{
		dump("A(int, const char *)");
		set_Buffer(_size, p_buf);
	}

	// Default counstructor
	A()
	{
		dump("A()");
	}

	// Copy counstructor
	A(const A& other)
	{
		dump("A(const A&)");
		set_Buffer(other._BufferSize, other._pBuffer);
	}

	A(A&& other)
	{
		dump("A(A&&)");
		move_Buffer(other);
	}
	
	// Assignment Operator
	A operator=(const A& other)
	{
		dump("A(operator=(const A&)");
		set_Buffer(other._BufferSize, other._pBuffer);
		return *this;
	}

	A operator=(A&& other)
	{
		dump("A(operator=(A&&)");
		move_Buffer(other);
		return *this;
	}

	// Destructor
	~A()
	{
		dump("~A()");
	}
};
int A::counter = 1;

void test_arg(A a_arg)
{
	a_arg.set_label("a_arg");
}

A test_ret()
{
	A a_local_func(8192);
	a_local_func.set_label("a_local_func");
	return a_local_func;
}

int main()
{
	printf("\nLESSON4: START");
	   
	A a{ 1024 };
	a.set_label("a");

	A* arr = new A[4];
	delete[] arr;

	A b{ 2048 };
	b.set_label("b");

	b = a;
	//b.operator=(a);

	test_arg(static_cast<A&&>(a));
	a = test_ret();

	printf("\nLESSON4: END");
	return 0;
}
