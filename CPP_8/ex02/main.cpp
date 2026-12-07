#include "MutantStack.hpp"

int main()
{
MutantStack<int> mstack;
if(mstack.begin() == mstack.end())
  std::cout << "begin and and iterators are both at the start.\n";
mstack.push(5);
if(*mstack.begin() == mstack.top())
  std::cout << "begin iterator and top value are equals after 1 push.\n";
mstack.push(17);
std::cout << mstack.top() << std::endl;
mstack.pop();
std::cout << mstack.size() << std::endl;
mstack.push(3);
mstack.push(5);
mstack.push(737);
mstack.push(0);

MutantStack<int>::iterator it = mstack.begin();
MutantStack<int>::iterator ite = mstack.end();
++it;
--it;
while (it != ite)
{
std::cout << *it << std::endl;
++it;
}
std::stack<int> s(mstack);
return 0;
}
