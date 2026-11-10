#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>



class Student { 
    private:
        int age;
        char* name;
        static int count; // this is a static value
        // inside classes, static values are handled a bit special, because unlike the other attributes which are per-object
        // static attributes are shared for all objects, so all objects get the same variable
        // so, in a sense, static variables are per-class and not per-object
        // if an object modifies its value, that change will be reflected for all other objects
        // it can be used for specific magic values tied to a given class, or, as we do in our example, keep track of the count of objects currently alive
        // when used inside of the class, we don't need "this->" for it, since it's an attribute tied to the current class rather than the object itself
        
        // as with other class attributes, static variables adhere to access modifiers (meaning that if we want it accessible OUTSIDE OF ITS INITIALIZATION SITE, we must make it public or make a getter for it)
        // the only place this variable is allowed to be accessed outside even if its private is when its value is assigned, it must be assigned a value and that's allowed, but anything else will fail

        const int test; // this is a const variable, meaning that once its value has been assigned, it cannot be changed whatsoever
        // in classes, we can either initialize them where we declare them
        // const int test = 0;
        // or we can initialize them in the constructors (but not inside them)!!!
    public:
        Student(): test(0) { // this construct is called an initializer list
            // it works for all constructors, and the syntax is ": class_attribute_name_1(value_to_assign_1), class_attribute_name_2(value_to_assign_2) ...."
            // its an easier way to initialize simple variables, and the class attributes don't need a "this->" in this case
            // members are initialized there before any constructor body runs
            // for const attributes, we can only assign them inside the initializer list!!
            //this->test = 0; WRONG - this will give error
            this->age = 0;
            this->name = new char[1]; // even an empty C-string needs room for '\0'
            this->name[0] = '\0';
            std::cout << "Default constructor called" << std::endl;
            count++; // increase the count when an object is created
        }

        Student(const char* name, int age): test(0) { // const variables MUST be assigned in all constructors if not initialized at their definition site (which does that automatically)
            this->age = age;
            if (name != nullptr) {
                this->name = new char[strlen(name) + 1]; // +1 for '\0' !!
                strcpy(this->name, name);
            }
            else {
                this->name = new char[1];
                this->name[0] = '\0';
            }
            std::cout << "Parameterized constructor called" << std::endl;
            count++;
        }

        Student(const Student& other): test(other.test) { // this is called a copy constructor
            // as with the other constructors, it allows us to define how our object is created given some sort of input
            // in this case, the input is another object, and we want to copy its attributes
            // this is like a regular parametrized constructor, where the attributes come from another object, instead of as plain variables in the argument list
            // in the copy constructor (and any other internal class functions), we can access the private attributes of objects of the same type (our class at hand)
            // the copy constructor is called in the following situations
            // Student s1;
            // Student s2 = s1; // not assignment, but copy constructor - the copy constructor is only used IF we initialize the value at definition, else something else is used 
            // (assignment operator - we'll learn it soon, but know that the default operator fails to properly copy pointers, so beware of this usage)
            // Student s3(s2);
            // Student s4{s3};
            // and also, in pass-by-value/return-by-value, when we'd have something like void f(Student s){...}, that argument there will get a copy via the copy constructor (same applies to the returned object if its of type Student)
            // note: the argument here must be a reference, or else we'll end in an endless loop, since it will be pass-by-value, a copy of it will be made via the copy constructor
            // which has the argument pass-by-value, and then another copy will be made via the copy ctor, and so on endlessly
            // that's why anything not a reference is not allowed by the compiler for this constructor
            // const is generally added just to prevent any mishaps during the construction that might alter the other object
            this->age = other.age;
            this->name = new char[strlen(other.name) + 1];
            strcpy(this->name, other.name); // since the other object must've been initialized from one of our constructors, we are sure that the name exists
            // so we can just copy whatever is there
            std::cout << "Copy constructor called" << std::endl;
            count++;
        }
        
        ~Student() {
            std::cout << "Destructor called" << std::endl;
            delete[] this->name;
            this->name = nullptr;
            count--; // decrease objects in destructor, we only track active objects at any time
        }

        int getAge() const { // now, const after the function definition is tied to classes
            // and it defines a sort-of contract between us and the program by a principle called const-correctness
            // functions with this keyword basically state that inside the function, we don't modify any attributes at all
            // for this function call, class attributes are marked as const and cannot be modified, yielding the same error as if we did this->test = 0;
            // so please, any function that doesn't modify the attributes, mark it as const
            // additionally, only const functions can be called on const objects and const references to objects
            // which is why, for example, in the copy constructor, instead of doing
            // this->age = other.age;
            // we could've done
            // this->age = other.getAge();
            // if const was removed here, we couldn't have done that
            return this->age;
        }

        void setAge(int age) {
            if (age > 0)
                this->age = age;
        }

        void setName(const char* name) {
            if (name == nullptr)
                return;
            char* copy = new char[strlen(name) + 1];
            strcpy(copy, name);
            delete[] this->name;
            this->name = copy;
        }

        char* getName() const {
            char* copy = new char[strlen(this->name) + 1];
            strcpy(copy, this->name);
            return copy;
        }

        void print() const {
            std::cout << "Student: " << this->name << ", age " << this->age << std::endl;
        }

        static int getCount() { // now, static functions are based on the same principle as static variables
            // they are shared per class
            // whereas for static variables we need not use "this->" (though it works, but it only confuses more since they are not tied to the current object at hand)
            // for static functions we cannot use "this->" inside of them at all, since they have no notion of "this"

            // they are accessed exactly like static variables as well (see below)
            return count;
        }
};

int Student::count = 0; // this is how we initialize (and access) a static value, via the "::" accessor, preceded by the class name, and followed by the name of the static attribute
// we also have to specify its type when we initialize it
// static variables cannot be initialized inside of the class or in any function at all, they must be global
// (at least that's what we'll do in this course)
// we could in theory have an attribute declared like "static const int MAX = 10;" which works, it can be initialized at its definition site
// or declare it like "static const int MAX;" inside the class and then, globally, do "const int Student::MAX = 10;" (retains the const qualifier)

int main() {
    Student s1;
    std::cout << "count: " << Student::getCount() << std::endl;
    Student s2("Ana", 20);
    std::cout << "count: " << Student::getCount() << std::endl;
    Student s3(s2);
    std::cout << "count: " << Student::getCount() << std::endl;
    Student s4 = s1;
    std::cout << "count: " << Student::getCount() << std::endl;
    Student* s5 = new Student(s2);
    std::cout << "count: " << Student::getCount() << std::endl;
    delete s5;
    s5 = nullptr;
    std::cout << "count: " << Student::getCount() << std::endl;
    return 0;
}
