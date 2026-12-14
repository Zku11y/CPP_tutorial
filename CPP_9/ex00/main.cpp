#include "BitcoinExchange.hpp"

int main(int ac, char **av){

  if(ac != 2){
    std::cerr << "Error: Wrong arguments, please only pass the input file's name.\n";
    return 1;
  }

  try{
    BitcoinExchange btc;
    if(!btc.in_print(av[1]))
      return 1;
  }catch(...){
    return 1;
  }

  return 0;
}
