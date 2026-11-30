#include "BitcoinExchange.hpp"
#include <cctype>
#include <exception>
#include <limits>
#include <fstream>
#include <string>
#include <sstream>

int get_date(std::string &line, size_t& i, size_t max, int &date){
  std::string buff;
  while(i < line.size() && isdigit(line[i]) && i < max){
    buff.push_back(line[i]);
    i++;
  }
  if(i != max) return -1;
  std::stringstream ss(buff);
  if(!(ss >> date))
    return -1;
  return date;
}

bool valid_date(const date &d)
{
  int days[] = {
      31, 28, 31, 30, 31, 30,
      31, 31, 30, 31, 30, 31
  };

  if (d.year < 1 || d.month < 1 || d.month > 12)
      return false;

  if (d.year % 4 == 0 &&
      (d.year % 100 != 0 || d.year % 400 == 0))
      days[1] = 29;

  return d.day >= 1 && d.day <= days[d.month - 1];
}

bool parse_line(std::string line, date &crnt_date){
    size_t i = 0;
    if(line.size() != 10)
      return (std::cerr << "Error: incorrect format\n", false);
    if(get_date(line, i, 4, crnt_date.year) == -1)
      return (std::cerr << "Error: conversion from string to int failed\n", false);
    if(line[i] != '-')
      return (std::cerr << "Error: incorrect format\n", false);
    i++;
    if(get_date(line, i, i + 2, crnt_date.month) == -1)
      return (std::cerr << "Error: conversion from string to int failed\n", false);
    if(line[i] != '-')
      return (std::cerr << "Error: incorrect format\n", false);
    i++;
    if(get_date(line, i, i + 2, crnt_date.day) == -1)
      return (std::cerr << "Error: conversion from string to int failed\n", false);
    if(!valid_date(crnt_date)) 
      return (std::cerr << "Error: bad input => " << line << "\n", false);

    return true;
}

bool BitcoinExchange::db_parser(std::string f){
  std::ifstream in_f(f.c_str());
  if(!in_f.is_open())
    return (std::cerr << "Error: could not open file.\n", false);
  
  std::string red;
  if (!std::getline(in_f, red) || red != "date,exchange_rate")
    return false;
  while(std::getline(in_f, red)){
    
    std::stringstream in_ff(red);
    std::string line;
    std::string extra;
    double val;
    if(!std::getline(in_ff, line, ',') || !(in_ff >> val) || (in_ff >> extra))
      return (std::cerr << "Error: conversion from string to number failed\n", false);
    date crnt_date = {};
    if(!parse_line(line, crnt_date))
      return false; 
    if (!(val >= 0) || val > std::numeric_limits<double>::max())
      return (std::cerr << "db Error: invalid exchange rate.\n", false);
    db[crnt_date] = val;
  }
  return true;
}

void BitcoinExchange::db_print(){  
  for(std::map<date, value>::iterator i = db.begin(); i != db.end(); i++){
    std::cout << i->first.year << "-" << i->first.month
      << "-" << i->first.day << "," << i->second << '\n';
  }
}

bool BitcoinExchange::in_print(){  
  std::ifstream in_f(f_in.c_str());
  if(!in_f.is_open())
    return (std::cerr << "Error: could not open file.\n", false);
  
  std::string red;
  if (!std::getline(in_f, red) || red != "date | value")
    return false;
  while(std::getline(in_f, red)){
    
    std::stringstream in_ff(red);
    std::string line;
    std::string extra;
    double val;
    if(!std::getline(in_ff, line, '|') || !(in_ff >> val) || (in_ff >> extra)){
      std::cerr << "Error: bad input => " << line << "\n";
      continue;
    }
    if (!line.empty() && line[line.size() - 1] == ' ')
      line.erase(line.size() - 1);
    date crnt_date = {};
    if(!parse_line(line, crnt_date))
      continue; 
    if (val < 0){
      std::cerr << "Error: not a positive number.\n";
      continue;
    }
    if(val > 1000 || val > std::numeric_limits<double>::max()){
      std::cerr << "Error: too large a number.\n";
      continue;
    }


    std::map<date, value>::iterator it;
    std::map<date, value>::iterator lowest = db.begin();

    for(it = db.begin(); it != db.end(); it++){
      if(it->first <= crnt_date)
        lowest = it;
      else
        break;
    }

    if(it == db.begin() || it == db.end()){
      std::cerr << "Error: couldn't find exchange rate. \n";
      continue;      
    }

    std::cout << lowest->first.year << "-" << lowest->first.month
      << "-" << lowest->first.day << " => " << val << " = " << val * lowest->second << '\n';

  }
  return true;
}

BitcoinExchange::BitcoinExchange(std::string db_file, std::string in_file){
  if(!db_parser(db_file)) throw std::exception();
  f_in = in_file;
}

BitcoinExchange::BitcoinExchange(BitcoinExchange &other): db(other.db), f_in(other.f_in){
}

BitcoinExchange &BitcoinExchange::operator=(BitcoinExchange &other){
  if(this != &other){
    db = other.db;
    f_in = other.f_in;
  }
  return *this;
}

BitcoinExchange::~BitcoinExchange(){
}
