#ifndef PMERGEME_HPP
#define PMERGEME_HPP
#include <vector>
#include <deque>
#include <iostream>
#include <time.h>
#include <cstdlib>
#include <exception>
#include <climits>
#include <cerrno>

typedef struct sk_data{
  int id;
  int pos;

  sk_data(int i = -1, int j = -1): id(i), pos(j){
  }
  
} data;

class PmergeMe{
private:
  std::vector<int> global_scope;
  std::deque<int> dglobal_scope;
  void sk_sort_vect();
  void sk_sort_dq();
  void recursive_vector(std::vector<data> &prev_scope_bigger, std::vector<data> &prev_scope_smaller);
  size_t binary_search_vector(std::vector<data> &bigger, data &smaller, size_t right);
  void insert_vector(std::vector<data> &current_scope_bigger, std::vector<data> &current_scope_smaller, data &leftover_smaller);
  void recursive_deque(std::deque<data> &prev_scope_bigger, std::deque<data> &prev_scope_smaller);
  size_t binary_search_deque(std::deque<data> &bigger, data &smaller, size_t right);
  void insert_deque(std::deque<data> &current_scope_bigger, std::deque<data> &current_scope_smaller, data &leftover_smaller);
public:
  PmergeMe(int &ac, char **&av);
  PmergeMe(PmergeMe const &other);
  PmergeMe &operator=(PmergeMe const &other);
  ~PmergeMe();


};

#endif
