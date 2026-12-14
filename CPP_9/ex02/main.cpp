#include "PmergeMe.hpp"



int main(int ac, char **av){
  try{
    PmergeMe Ford_Johnson(ac, av);
  }catch(...){
    return 1;
  }
  return 0;
}
