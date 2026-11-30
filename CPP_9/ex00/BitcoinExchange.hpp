#include <iostream>
#include <fstream>
#include <string>
#include <map>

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
  
public:
  BitcoinExchange(std::string db_file, std::string in_file);
  BitcoinExchange(BitcoinExchange &other);
  BitcoinExchange &operator=(BitcoinExchange &other);
  ~BitcoinExchange();  

  bool db_parser(std::string f);
  bool in_parser(std::string f);
  void db_print();
  bool in_print();
};
