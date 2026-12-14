#include "PmergeMe.hpp"

bool parse_nb(char **&av, std::vector<int> &global_scope, std::deque<int> &dglobal_scope){
  for(int i = 1; av[i]; ++i){
    char *endptr = NULL;
    errno = 0;
    long tmp = std::strtol(av[i], &endptr, 10);
    if (endptr == av[i] || *endptr != '\0' || tmp > INT_MAX || tmp < INT_MIN || tmp <= 0 || errno == ERANGE)
      return (std::cerr << "Parse Error: Numbers must be positive valid integers\n", false);
    global_scope.push_back(static_cast<int>(tmp));
    dglobal_scope.push_back(static_cast<int>(tmp));
  }
  return true;
}

size_t sk_jacobsthal(size_t n){
  size_t prev = 0;
  size_t crnt = 1;

  if(n == 0 || n == 1)
    return n;

  for(size_t i = 1; i < n; ++i){
    size_t tmp = crnt;
    crnt = crnt + 2 * prev;
    prev = tmp;
  }

  return crnt;
}

size_t PmergeMe::binary_search_vector(std::vector<data> &bigger, data &smaller, size_t right){

    size_t left = 0;

    while(left < right){
        size_t mid = left + (right - left) / 2;

        if(global_scope[bigger[mid].id] < global_scope[smaller.id])
            left = mid + 1;
        else
            right = mid;
    }

    return left;
}

void PmergeMe::insert_vector(std::vector<data> &current_scope_bigger, std::vector<data> &current_scope_smaller, data &leftover_smaller){

  std::vector<int> partner_ids;

  for(size_t i = 0; i < current_scope_bigger.size(); ++i)
      partner_ids.push_back(current_scope_bigger[i].id);

  if(leftover_smaller.id != -1)
      current_scope_smaller.push_back(leftover_smaller);

  current_scope_bigger.insert(current_scope_bigger.begin(), current_scope_smaller[0]);

  size_t prev = 1;

  for(size_t n = 3; prev < current_scope_smaller.size(); ++n){

      size_t crnt = sk_jacobsthal(n);

      if(crnt > current_scope_smaller.size())
          crnt = current_scope_smaller.size();

      for(size_t i = crnt; i > prev; --i){

          size_t index = i - 1;

          size_t right = current_scope_bigger.size();

          if(index < partner_ids.size()){

              for(size_t j = 0; j < current_scope_bigger.size(); ++j){

                  if(current_scope_bigger[j].id == partner_ids[index]){
                      right = j;
                      break;
                  }
              }
          }

          size_t pos = binary_search_vector(current_scope_bigger, current_scope_smaller[index], right);
          current_scope_bigger.insert(current_scope_bigger.begin() + pos, current_scope_smaller[index]);
      }

      prev = crnt;
  }

}

void PmergeMe::recursive_vector(std::vector<data> &prev_scope_bigger, std::vector<data> &prev_scope_smaller){
  if(prev_scope_bigger.size() <= 1)
    return;

  std::vector<data> current_scope_bigger;
  std::vector<data> current_scope_smaller;
  data leftover_smaller;

  for(size_t i = 0; i < prev_scope_bigger.size(); i += 2){
    if(i + 1 == prev_scope_bigger.size()){
      leftover_smaller.id = prev_scope_bigger[i].id;
      leftover_smaller.pos = i;
      break;
    }
    if(global_scope[prev_scope_bigger[i].id] >= global_scope[prev_scope_bigger[i + 1].id]){
      current_scope_bigger.push_back(data(prev_scope_bigger[i].id, i));
      current_scope_smaller.push_back(data(prev_scope_bigger[i + 1].id, i + 1));
    }
    else{
      current_scope_smaller.push_back(data(prev_scope_bigger[i].id, i));
      current_scope_bigger.push_back(data(prev_scope_bigger[i + 1].id, i + 1));
    }
  }

  if(current_scope_bigger.size() > 1)
    recursive_vector(current_scope_bigger, current_scope_smaller);

  insert_vector(current_scope_bigger, current_scope_smaller, leftover_smaller);

  std::vector<data> prev_tmp_bigger;
  std::vector<data> prev_tmp_smaller;

  prev_tmp_bigger.reserve(prev_scope_bigger.size());
  prev_tmp_smaller.reserve(prev_scope_smaller.size());

  for(size_t i = 0; i < current_scope_bigger.size(); ++i){

      size_t pos = current_scope_bigger[i].pos;

      prev_tmp_bigger.push_back(prev_scope_bigger[pos]);
      prev_tmp_smaller.push_back(prev_scope_smaller[pos]);
  }

  prev_scope_bigger.swap(prev_tmp_bigger);
  prev_scope_smaller.swap(prev_tmp_smaller);
}

double sk_get_time(){
  struct timespec ts;

  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0);
}

void PmergeMe::sk_sort_vect(){
  std::vector<data> current_scope_bigger;  
  std::vector<data> current_scope_smaller;  

  data leftover_smaller;
  for(size_t i = 0; i < global_scope.size(); i += 2){
    if(i + 1 == global_scope.size()){
      leftover_smaller.id = i;
      leftover_smaller.pos = i;
      break;
    }

    if(global_scope[i] >= global_scope[i + 1]){
      current_scope_bigger.push_back(data(i, i));
      current_scope_smaller.push_back(data(i + 1, i + 1));
    }
    else{
      current_scope_bigger.push_back(data(i + 1, i + 1));
      current_scope_smaller.push_back(data(i, i));
    }
  }  
  
  recursive_vector(current_scope_bigger, current_scope_smaller);
  insert_vector(current_scope_bigger, current_scope_smaller, leftover_smaller);  

  std::vector<int> final_tmp;

  for(size_t i = 0; i < current_scope_bigger.size(); ++i){
    final_tmp.push_back(global_scope[current_scope_bigger[i].id]);
  }

  global_scope.swap(final_tmp);
}

size_t PmergeMe::binary_search_deque(std::deque<data> &bigger, data &smaller, size_t right){

    size_t left = 0;

    while(left < right){
        size_t mid = left + (right - left) / 2;

        if(dglobal_scope[bigger[mid].id] < dglobal_scope[smaller.id])
            left = mid + 1;
        else
            right = mid;
    }

    return left;
}

void PmergeMe::insert_deque(std::deque<data> &current_scope_bigger, std::deque<data> &current_scope_smaller, data &leftover_smaller){

  std::deque<int> partner_ids;

  for(size_t i = 0; i < current_scope_bigger.size(); ++i)
      partner_ids.push_back(current_scope_bigger[i].id);

  if(leftover_smaller.id != -1)
      current_scope_smaller.push_back(leftover_smaller);

  current_scope_bigger.insert(current_scope_bigger.begin(), current_scope_smaller[0]);

  size_t prev = 1;

  for(size_t n = 3; prev < current_scope_smaller.size(); ++n){

      size_t crnt = sk_jacobsthal(n);

      if(crnt > current_scope_smaller.size())
          crnt = current_scope_smaller.size();

      for(size_t i = crnt; i > prev; --i){

          size_t index = i - 1;

          size_t right = current_scope_bigger.size();

          if(index < partner_ids.size()){

              for(size_t j = 0; j < current_scope_bigger.size(); ++j){

                  if(current_scope_bigger[j].id == partner_ids[index]){
                      right = j;
                      break;
                  }
              }
          }

          size_t pos = binary_search_deque(current_scope_bigger, current_scope_smaller[index], right);
          current_scope_bigger.insert(current_scope_bigger.begin() + pos, current_scope_smaller[index]);
      }

      prev = crnt;
  }

}

void PmergeMe::recursive_deque(std::deque<data> &prev_scope_bigger, std::deque<data> &prev_scope_smaller){
  if(prev_scope_bigger.size() <= 1)
    return;

  std::deque<data> current_scope_bigger;
  std::deque<data> current_scope_smaller;
  data leftover_smaller;

  for(size_t i = 0; i < prev_scope_bigger.size(); i += 2){
    if(i + 1 == prev_scope_bigger.size()){
      leftover_smaller.id = prev_scope_bigger[i].id;
      leftover_smaller.pos = i;
      break;
    }
    if(dglobal_scope[prev_scope_bigger[i].id] >= dglobal_scope[prev_scope_bigger[i + 1].id]){
      current_scope_bigger.push_back(data(prev_scope_bigger[i].id, i));
      current_scope_smaller.push_back(data(prev_scope_bigger[i + 1].id, i + 1));
    }
    else{
      current_scope_smaller.push_back(data(prev_scope_bigger[i].id, i));
      current_scope_bigger.push_back(data(prev_scope_bigger[i + 1].id, i + 1));
    }
  }

  if(current_scope_bigger.size() > 1)
    recursive_deque(current_scope_bigger, current_scope_smaller);

  insert_deque(current_scope_bigger, current_scope_smaller, leftover_smaller);

  std::deque<data> prev_tmp_bigger;
  std::deque<data> prev_tmp_smaller;

  for(size_t i = 0; i < current_scope_bigger.size(); ++i){

      size_t pos = current_scope_bigger[i].pos;

      prev_tmp_bigger.push_back(prev_scope_bigger[pos]);
      prev_tmp_smaller.push_back(prev_scope_smaller[pos]);
  }

  prev_scope_bigger.swap(prev_tmp_bigger);
  prev_scope_smaller.swap(prev_tmp_smaller);
}

void PmergeMe::sk_sort_dq(){
  std::deque<data> current_scope_bigger;  
  std::deque<data> current_scope_smaller;  

  data leftover_smaller;
  for(size_t i = 0; i < dglobal_scope.size(); i += 2){
    if(i + 1 == dglobal_scope.size()){
      leftover_smaller.id = i;
      leftover_smaller.pos = i;
      break;
    }

    if(dglobal_scope[i] >= dglobal_scope[i + 1]){
      current_scope_bigger.push_back(data(i, i));
      current_scope_smaller.push_back(data(i + 1, i + 1));
    }
    else{
      current_scope_bigger.push_back(data(i + 1, i + 1));
      current_scope_smaller.push_back(data(i, i));
    }
  }  
  
  recursive_deque(current_scope_bigger, current_scope_smaller);
  insert_deque(current_scope_bigger, current_scope_smaller, leftover_smaller);  

  std::deque<int> final_tmp;

  for(size_t i = 0; i < current_scope_bigger.size(); ++i){
    final_tmp.push_back(dglobal_scope[current_scope_bigger[i].id]);
  }

  dglobal_scope.swap(final_tmp);

}

PmergeMe::PmergeMe(int &ac, char **&av){
  if(ac < 2){
    std::cerr << "Args Error: Must pass atleast 1 number to start\n";
    throw std::exception();
  }
  double start_parse_time = sk_get_time();
  if(!parse_nb(av, global_scope, dglobal_scope))
    throw std::exception();

  double parse_time = sk_get_time() - start_parse_time;
  
  std::cout << "Before Ford Johnson sort: ";
  for(size_t i = 0; i < global_scope.size(); ++i){
    std::cout << global_scope[i];
    if(i + 1 < global_scope.size())
      std::cout << " ";
  }
  std::cout << "\n";  

  double vect_start_time = sk_get_time();
  sk_sort_vect();
  double vect_end_time = sk_get_time(); 

  double deque_start_time = sk_get_time();
  sk_sort_dq();
  double deque_end_time = sk_get_time(); 

  std::cout << "After Ford Johnson sort: ";
  for(size_t i = 0; i < global_scope.size(); ++i){
    std::cout << global_scope[i];
    if(i + 1 < global_scope.size())
      std::cout << " ";
  }
  std::cout << "\n";  

  std::cout << "Time elapsed to sort " << global_scope.size() << " elements with std::vector is : " << (vect_end_time - vect_start_time) + parse_time << " ms\n";
  std::cout << "Time elapsed to sort " << dglobal_scope.size() << " elements with std::deque is : " << (deque_end_time - deque_start_time) + parse_time << " ms\n";
}

PmergeMe::PmergeMe(PmergeMe const &other): global_scope(other.global_scope), dglobal_scope(other.dglobal_scope){
}

PmergeMe &PmergeMe::operator=(PmergeMe const &other){
  if(this != &other){
    global_scope = other.global_scope;
    dglobal_scope = other.dglobal_scope;
  }

  return *this;
}

PmergeMe::~PmergeMe(){
}
