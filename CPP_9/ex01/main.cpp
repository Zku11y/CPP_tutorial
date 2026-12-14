#include "RPN.hpp"

int main(int ac, char **av){
  if(ac != 2)
    return (std::cerr << "Error: must pass whole equation in 1 argument in Reverse Polish Notation\n", 1);

  RPN rpn;
  int ret = rpn.sk_rpn(av[1]);
  if(ret == 0)
    return (std::cout << rpn.get_res() << "\n", 0);
  else
    return (std::cerr << "Error\n", 1);
 }
