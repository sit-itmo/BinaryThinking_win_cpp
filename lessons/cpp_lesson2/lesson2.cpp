#include <stdio.h>
#include <string>


class Circle
{
private:
	const char * const _TAG;
	float _CenterX = 0;
	float _CenterY = 0;
	float _Radius = 0;
	
public:
	static int InstanceCounter;

	inline float get_CenterX() const { return _CenterX; }
	inline float get_CenterY() const { return _CenterY; }
	inline float get_Radius() const { return _Radius; }

	Circle(const char *p_tag="NONE") : _TAG(p_tag) {InstanceCounter++; }
	
	Circle(float x, float y=0, float r=0, const char *p_tag = "NONE")
		: _TAG(p_tag), _CenterX(x), _CenterY(y), _Radius(r)
	{
		InstanceCounter++;
	}


	Circle(float r, const char *p_tag = "NONE")
		: _TAG(p_tag), _CenterX(0), _CenterY(0), _Radius(r)
	{}
	~Circle() { InstanceCounter--; }

	float Area() const;
	void Dump() const;
	
	void Scale(float delta);

	bool SelfCheck() const;
};

int Circle::InstanceCounter = 0;

Circle g_C;

int test_circle()
{
	const Circle c = {1, 2, 4, "HELLO"};
	
	const float *p_raw_access = (const float *)&c;

	int x = c.get_CenterX();
	return x;
}


struct A 
{
	A() {} // Default constructor
	~A() {} // Destructor
	A(const A&) {} // Copy constructor
	void operator=(const A&) {} // assign operator 
};

struct SPoint
{
    int x;
    int y;

	void display();
	void display(const char *p_tag);
	SPoint();
	SPoint(const SPoint &other);
	SPoint(int _x, int _y);
	~SPoint();
};

void SPoint::display()
{
	printf("\n{0x%llx}[(%d, %d)]", this, this->x, y);
}

void SPoint::display(const char *p_tag)
{
	printf("\n{0x%llx}[(%d, %d) %s]", this, this->x, y, p_tag);
}


SPoint::SPoint()
{
	printf("\n{0x%llx}[Create_%d_(%d, %d)]", this, __LINE__, x, y);
}

SPoint::SPoint(const SPoint &other)
{
	x = other.x;
	y = other.y;
	printf("\n{0x%llx}[Create_%d_(%d, %d)]", this, __LINE__, x, y);
}

SPoint::SPoint(int _x, int _y)
{
	x = _x;
	y = _y;
	printf("\n{0x%llx}[Create_%d_(%d, %d)]", this, __LINE__, x, y);
}

SPoint::~SPoint()
{
	printf("\n{0x%llx}[Delete(%d, %d)]", this, x, y);
}



int magic_test(int x, int y)
{
	std::string s;
    int v = x + y;
    printf("\n%d + %d = %d", x, y, v);
    return v;
}

int magic_test(SPoint s)
{
    int v = s.x + s.y;
    printf("\n%d + %d = %d", s.x, s.y, v);
    return v;
}

extern "C" int super_test(int c);

int tttu(A c)
{
	return 0;
}

int main()
{
	test_circle();
	{
		A a;
		A b = a;

		tttu(b);
		a = b;
	}


	//int ttt = sizeof(a);

	super_test(6);
	{
		SPoint p(1, 2);
	
		printf("AAAAAAAAA");
	
	}


    SPoint p;
    int sz = sizeof(struct SPoint);
    p.x = 10;
    p.y = 11;
	p.display();
	

    int v = magic_test(p);

    printf("Hello World!");
    return 0;
}



