#include "lesson6.h"

void TestCall(Shape *p_shape)
{
    printf("\n-----------");
    p_shape->Print();
}

int main()
{
    Shape shape(1, 2);
    Rectangle rect(1, 2, 3, 4);
    Circle circle(Point2D{ 1, 2 }, 3);
    Shape* p_shape = nullptr;
    
    Shape* pp_shapes[] = {
        &circle,
        &rect
    };


    float f = 56.78f;
    int x = static_cast<int>(f);
    //Rectangle xx = reinterpret_cast<Rectangle>(shape);
    //static_cast<>();
    //dynamic_cast<>();

    C ccc;
    //D testd = static_cast<D>(ccc);

    Shape* p_ = static_cast<Shape*>(&circle);

    char buf[] = { 'a', 'b', 0 };
    const char* aaa = "Hello!";
    
    char* test = const_cast<char*>(aaa);
    char* test2 = (char*)aaa;
    

    //const_cast<>();



    for (int i = 0; i < (sizeof(pp_shapes) / sizeof(pp_shapes[0])); i++)
    {

        Rectangle* p_rect = dynamic_cast<Rectangle*>(pp_shapes[i]);
        pp_shapes[i]->Print();
    }
    
    return 0;
}