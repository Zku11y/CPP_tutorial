#include "RPN.hpp"

int sk_add(double a, double b, std::stack<double> &stack){
  return (stack.push(a + b), 0);
}

int sk_sub(double a, double b, std::stack<double> &stack){
  return (stack.push(a - b), 0);
}

int sk_mult(double a, double b, std::stack<double> &stack){
  return (stack.push(a * b), 0);
}

int sk_div(double a, double b, std::stack<double> &stack){
  if(b == 0)
    return -1;

  stack.push(a / b);
  return 0;
}

int sk_operate(std::stack<double> &stack, char op){
  double a, b;

  if(stack.empty())
    return -1;  
  b = stack.top();
  stack.pop();

  if(stack.empty())
    return -1;
  a = stack.top();
  stack.pop();

  if(op == '+') return sk_add(a, b, stack);
  if(op == '-') return sk_sub(a, b, stack);
  if(op == '*') return sk_mult(a, b, stack);
  if(op == '/') return sk_div(a, b, stack);

  return 0;
}

int RPN::sk_rpn(std::string eq){
  
  std::stack<double> stack;
  bool num_flag = false;

  for(size_t i = 0; i < eq.size(); i++){
    if(eq[i] == ' '){
      if(num_flag) num_flag = !num_flag;      
      continue;
    }
    if(!std::isdigit(eq[i]) &&
      eq[i] != '+' && eq[i] != '-' &&
      eq[i] != '*' && eq[i] != '/') return 1;

    if(std::isdigit(eq[i]) && !num_flag){
      stack.push(eq[i] - '0');
      num_flag = !num_flag;
      continue;
    }
    else if(std::isdigit(eq[i]) && num_flag)
      return 1;

    if(num_flag)
      num_flag = !num_flag;

    if(sk_operate(stack, eq[i]) == -1)
      return 1;

    if(!(stack.top() <= std::numeric_limits<double>::max() &&
         stack.top() >= -std::numeric_limits<double>::max()))
      return 1;
  }

  if(stack.size() != 1) return 1;
  res = stack.top();
  return 0;
}

double RPN::get_res(){
  return res;
}

RPN::RPN(): res(0.0){
}

RPN::RPN(RPN const &other): res(other.res){
}

RPN &RPN::operator=(RPN const &other){
  if(this != &other){
    res = other.res;
  }

  return *this;
}

RPN::~RPN(){
}
