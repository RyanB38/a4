#ifndef __IQUEUE_H
#define __IQUEUE_H

template <typename T>
class IQueue {
public:
	// inserts <item> in the queue
	// CONDITIONS: if insertion fails (ex cannot resize the array),
	//   the queue should not be changed 
	virtual void enqueue(const T& item) = 0;

	// extracts an element from the queue, and returns its value in the
	// reference parameter <item>.
	// RETURNS true if extraction succeeds, otherwise false.
	// CONDITIONS: if extraction fails, <item> should not be modified
	virtual bool dequeue(T & item) = 0;

	// returns the number of elements in the queue
	virtual int size() = 0;

	// returns the capacity of the queue, or the amount of memory allocated
	// for the data structure, as a multiple of items
	virtual int capacity() = 0;

	// destructor must be virtual to correctly free the memory allocated
	virtual ~IQueue() {};
};

#endif
