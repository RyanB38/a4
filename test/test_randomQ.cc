#include <gtest/gtest.h>
#include <chrono>
#include "RandomQ.h"
#include <iostream>

// Define a test fixture class
class RandomQTest : public ::testing::Test {
protected:
  // we test a RandomQ queue
  IQueue<int> * queue;

  void SetUp() override {
    // allocate the queue
    queue = new RandomQ<int>();
  }

  void TearDown() override {
    // free the queue
    delete queue;
  }
};

// The tests using the fixture
// no dequeue from empty queue
TEST_F(RandomQTest, NoDequeueEmpty) {
	int item=100;
	EXPECT_FALSE(queue->dequeue(item));
	EXPECT_EQ(item, 100);
	queue->enqueue(100);
	EXPECT_TRUE(queue->dequeue(item));
	EXPECT_TRUE(item == 100);
}

// dequeue extracts correctly
TEST_F(RandomQTest, DequeueExtracts) {
	int item, item2;
	queue->enqueue(201);
	queue->enqueue(202);
	EXPECT_TRUE(queue->dequeue(item));
	EXPECT_TRUE((item <= 202) && (item >= 201));
	EXPECT_TRUE(queue->dequeue(item2));
	EXPECT_TRUE((item2 <= 202) && (item2 >= 201));
	EXPECT_TRUE(item != item2);
	EXPECT_FALSE(queue->dequeue(item));
}

// dynamic memory policy for growing
TEST_F(RandomQTest, GrowPolicy) {
	for (int i=1; i<=16384; i++) {
		queue->enqueue(i);
		EXPECT_TRUE(queue->size() == i);
		EXPECT_TRUE(queue->size() <= queue->capacity());
		EXPECT_TRUE(queue->capacity() <= 2*queue->size() + 2);
	}
}

// dynamic memory policy for shrinking
TEST_F(RandomQTest, ShrinkPolicy) {
	for (int i=1; i<=16384; i++) {
		queue->enqueue(i);
	}
	// extract
	int item;
	for (int i=1; i<=16384; i++) {
		EXPECT_TRUE(queue->dequeue(item));
		EXPECT_TRUE(queue->capacity() <= 3*queue->size() + 3);
	}
}

// enqueue/dequeue runs in time O(1)
TEST_F(RandomQTest, FastNDeque) {
  // add 3 items
  queue->enqueue(1);
  queue->enqueue(2);
  queue->enqueue(3);

  int item;

  // measure a long sequence of inserts/removals if n=3
  auto start1 = std::chrono::high_resolution_clock::now();
  for (int i=1; i<=1000000; i++) {
    queue->enqueue(i);
    queue->dequeue(item);
  }
  auto end1 = std::chrono::high_resolution_clock::now();

  // add 100 million items
  for (int i=1; i<=100000000; i++) {
    queue->enqueue(i);
  }

  // measure a long sequence of inserts/removals if n=1000003
  auto start1M = std::chrono::high_resolution_clock::now();  
  for (int i=1; i<=1000000; i++) {
    queue->enqueue(i);
    queue->dequeue(item);
  }
  auto end1M = std::chrono::high_resolution_clock::now();  

  // calculate running time in the two cases
  auto duration1 =
    std::chrono::duration_cast<std::chrono::microseconds>(end1 - start1);
  auto duration1M =
    std::chrono::duration_cast<std::chrono::microseconds>(end1M - start1M);

  std::cout << "1: " << duration1.count() << "\n10^7: " << duration1M.count() << std::endl;
  EXPECT_TRUE(duration1M.count() <= 10*duration1.count());
}
