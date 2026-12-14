#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <map>
#include <cctype>
#include <exception>
#include <limits>
#include <fstream>
#include <string>
#include <sstream>

typedef struct sk_date{
  int year;
  int month;
  int day; 
  
  bool operator<(struct sk_date const &other) const{
    if(year != other.year) return year < other.year;
    if(month != other.month) return month < other.month;

    return day < other.day;
  }

  bool operator==(struct sk_date const &other) const{
    if(year == other.year && month == other.month && day == other.day)
      return true;
    return false;
  }

  bool operator<=(struct sk_date const &other) const{
    return ((*this < other) || (*this == other)); 
  }

} date;

typedef double value;

class BitcoinExchange{
private:
  std::map<date, value> db;
  std::string f_in;
  bool db_parser(std::string f);
  
public:
  
  BitcoinExchange();
  BitcoinExchange(BitcoinExchange const &other);
  BitcoinExchange &operator=(BitcoinExchange const &other);
  ~BitcoinExchange();  

  void db_print();
  bool in_print(std::string in_file);
};

#endif
