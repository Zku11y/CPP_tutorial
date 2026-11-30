#include <exception>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include "BitcoinExchange.hpp"

int main(int ac, char **av){

  if(ac != 2) return 1;

  try{
    BitcoinExchange btc("./data.csv", av[1]);
    std::cout << "init Done\n";
    // btc.db_print();
    // std::cout << "db print Done\n";
    btc.in_print();
    std::cout << "in print Done\n";
  }catch(std::exception &e){
    std::cout << e.what() << std::endl;
    return 1;
  }

  return 0;
}
