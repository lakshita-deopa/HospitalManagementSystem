#include "Person.h"
#include <iostream>
using namespace std;

Person::Person() : id(0), name(""), age(0) {}

Person::Person(int id, string name, int age)
    : id(id), name(name), age(age) {}

int Person::getId() const { return id; }
string Person::getName() const { return name; }
int Person::getAge() const { return age; }

void Person::display() {
    cout << "ID: " << id << ", Name: " << name << ", Age: " << age << endl;
}