#include "RPN.hpp"

int main(int ac, char **av){
  if(ac != 2)
    return (std::cerr << "Error: must pass whole equation in 1 argument in Reverse Polish Notation\n", 1);

  double result;
  int ret = sk_rpn(av[1], result);
  if(ret == 0)
    return (std::cout << "Success! equation result is : " << result << "\n", 0);
  else
    return (std::cout << "Error\n", 1);
 }
