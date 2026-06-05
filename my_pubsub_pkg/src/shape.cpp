#include <iostream>
#include <string>
#include "shape.hpp"
using namespace std;

Shape::Shape(){
    Area = 0;
}

Rectangle::Rectangle(){
}

double Shape::getArea(){
    return Area;
}

double Rectangle::inf_getArea(double height, double width){
    getArea();
    Area = height * width;
    return Area;
}

double Circle::inf_getArea(double radius){
    getArea();
    Area = radius* radius* 3.14;
    return Area;
}
