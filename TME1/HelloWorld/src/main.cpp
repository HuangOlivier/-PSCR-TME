#include <iostream>

size_t tab[10]={0,1,2,3,4,5,6,7,8,9};
int main() {
    std::cout << "Hello World!" << std::endl;
    for (size_t i=9; i > 0 ; i--) {
        std::cout <<i; 
        if (tab[i] - tab[i-1] != 1) {
            std::cout << "probleme !";
        }
    }   
    std::cout <<std::endl;
return 0;
}