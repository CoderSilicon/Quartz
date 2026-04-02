#include <iostream>

int main() {
    int* p = new int(100); // Dynamically allocate an integer
    delete p;              // Free the allocated memory
    *p = 110;              // Segmentation fault: Accessing memory that has been freed
    return 0;
}
