#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <stdexcept>
#include <iostream>

template <typename T>

class Array{
private:
  T* arr;
  unsigned int _size;

public:

  Array();
  Array(unsigned int n);
  Array(Array const &other);
  Array &operator=(Array const &other);
  ~Array();

  T& operator[](unsigned int a);
  const T& operator[](unsigned int a) const;
  unsigned int size(void) const;  

};


 template <typename T>
 Array<T>::Array(): arr(NULL), _size(0){
}

 template <typename T>
 Array<T>::Array(unsigned int n): arr(new T[n]()), _size(n){
 }


 template <typename T>
 Array<T>::Array(Array const &other): arr(NULL), _size(other._size){

  if(_size == 0)
    return;

  arr = new T[other._size]();

  for(unsigned int i = 0; i < _size; i++){
    arr[i] = other.arr[i];
  }

 }



 template <typename T>
 Array<T> &Array<T>::operator=(Array const &other){

  if(this == &other)
    return *this;
     
  if(other.size() == 0)
    return (delete[] arr, arr = NULL, _size = 0, *this);

  T *tmp = NULL;
  
  tmp = new T[other._size]();

  for(unsigned int i = 0; i < other._size; i++){
    tmp[i] = other.arr[i];
  }

  return (delete[] arr, arr = tmp, _size = other._size, *this);
 }

 template <typename T>
 Array<T>::~Array(){
   delete[] arr;
 }

template <typename T>
const T &Array<T>::operator[](unsigned int a) const{
  if(a >= _size){
    throw std::out_of_range("Index out of range");
  }

  return arr[a];
}

template <typename T>
T &Array<T>::operator[](unsigned int a){
  if(a >= _size){
    throw std::out_of_range("Index out of range");
  }

  return arr[a];
}

template <typename T>
unsigned int Array<T>::size() const {
  return _size;
}

#endif