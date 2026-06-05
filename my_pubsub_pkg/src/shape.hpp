#pragma once
#include <iostream>
#include <string>

using namespace std;

class Shape{
protected:
    double Area;
public:
    double getArea();
    Shape();
};

class Rectangle : public Shape{
public:
    double inf_getArea(double height,double width);
    Rectangle();
};

class Circle : public Shape{
public:
    double inf_getArea(double radius);
    Circle();
};



