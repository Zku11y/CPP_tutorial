#include <vector>
#include <deque>
#include <iostream>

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
  void sk_sort();
  void sk_sort_vect();
  void sk_sort_dq();
  void sk_sort_merge();  
  void recursive_vector(std::vector<data> &prev_scope_bigger, std::vector<data> &prev_scope_smaller);
  size_t binary_search_vector(std::vector<data> &bigger, data &smaller, size_t right);
  void insert_vector(std::vector<data> &current_scope_bigger, std::vector<data> &current_scope_smaller, data &leftover_smaller);
public:
  PmergeMe(int &ac, char **&av);
  PmergeMe(PmergeMe const &other);
  PmergeMe &operator=(PmergeMe const &other);
  ~PmergeMe();


};
