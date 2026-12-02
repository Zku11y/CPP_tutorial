#include "easyfind.hpp"

int main(){
    
  int vect_size = 100000;
  int max_rand = 100000;

  std::srand(std::time(NULL));
  
  std::vector<int> a;

  for(int i = 0; i < vect_size; i++){
    a.push_back(i);
  }
  
  std::vector<int>::iterator it;
  for(int i = 0; i < 10; i++){

    it = easyfind(a, (std::rand() % max_rand) + 1);
    if(it == a.end())
      return (std::cerr << "Error: Couldn't find the number.\n", 1);  

    std::cout << "Found it! your number is: " << *it << "\n";

  }
  return 0;
}
