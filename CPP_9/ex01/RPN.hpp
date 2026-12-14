#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <stack>
#include <cctype>
#include <string>
#include <limits>

class RPN{
private:
  double res;
  
public:
  RPN();
  RPN(RPN const &other);
  RPN &operator=(RPN const &other);
  ~RPN();

  int sk_rpn(std::string eq);
  double get_res();

};

#endif
