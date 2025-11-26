#ifndef __RANDOMQ_H
#define __RANDOMQ_H

#include "IQueue.h"
#include <random>
// RandomQ class the will use a circular array structure. Queves new items at the end and dequeves an item at random. 
// uses a dynamic array to store its date
template <typename T>
class RandomQ : public IQueue<T> {
private:
// integer that holds the index for the first and last item capacity of array and amount of item in array
int first, last, arrayCapacity, arraySize;
T *array;
std::mt19937 rng;
// private checksize function checks if the array need to be resized
void resize();
public:
	// default constructor, no allocation.
	RandomQ();

	virtual void enqueue(const T& item);

	// extracts an element from the queue, and returns its value in the
	// reference parameter <item>.
	// RETURNS true if extraction succeeds, otherwise false.
	// CONDITIONS: if extraction fails, <item> should not be modified
	virtual bool dequeue(T & item);

	// returns the number of elements in the queue
	virtual int size() override{
		return arraySize;
	}

	// returns the capacity of the queue, or the amount of memory allocated
	// for the data structure, as a multiple of items
	virtual int capacity() override{
		return arrayCapacity;
	}

	// destructor must be virtual to correctly free the memory allocated
	virtual ~RandomQ();
};



//***************** inplementation *************
// *********************************************

// default constructor; seeds the RNG using a static rng created using the std::random library
template <typename T>
RandomQ<T>::RandomQ()
	: first(0), last(0), arrayCapacity(0), arraySize(0), array(nullptr), rng(std::random_device{}()){}

// ****************
// deconstructor that deletes the array that is stored within the class to prevent a memory leak
template <typename T>
RandomQ<T>::~RandomQ() {
	delete[] array;
}
// enqueves an item at the end of the array and checks if the array will need to be resized first
template <typename T>
void RandomQ<T>::enqueue(const T& item) {
	resize();
	array[last] = item;
	last = (last + 1) % arrayCapacity;
	arraySize++;
}

// ********************
// first ensures the array is not empty and if it is returns false. otherwise it picks a random index and swaps it with the first item then dequeves the first item
template <typename T>
bool RandomQ<T>::dequeue(T & item) {
	if(arraySize == 0 || arrayCapacity == 0){
		return false;
	}else{
		// generates a random number between 0 and 
		std::uniform_int_distribution<int> dist(0, arraySize-1);
		int randIndex = (first+dist(rng)) % arrayCapacity;
		// switches the item at randomindex with the one at first
		std::swap(array[randIndex], array[first]);
		// pop the first item
		item = array[first];
		first = (first + 1) % arraySize;
		arraySize--;
		// resize if needed
		resize();
		return true;
	}
}
// resize function that checks if the array is full or at 1/3 capacity and copies and resizes if needed
template <typename T>
void RandomQ<T>::resize() {
	int newCapacity;
	T *newArray;
	// checks to see if array is in need of resize if not exits the function
	if(arraySize == arrayCapacity && arrayCapacity == 0){
		newCapacity = 1;
	}else if(arraySize == arrayCapacity){
		newCapacity = arrayCapacity * 2;
	}else if(3 * arraySize < arrayCapacity && arraySize > 0){
		newCapacity = 2 * arraySize;
	}else{
		return;
	}
	// creates a new array and copies over items as needed
	newArray = new T[newCapacity];
	for(int i = 0; i < arraySize; i++){
			newArray[i] = array[(first + i) % arrayCapacity];
	}
	// deletes old array and assigns the member pointer to the newly copied array
	delete[] array;
	array = newArray;
	arrayCapacity = newCapacity;
	first = 0;
	last = arraySize;

}

#endif
