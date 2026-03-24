#include "pch.h"
#include "CppUnitTest.h"

struct Node {
	int data;
	Node* next;
};

struct Queue {
	Node* head = nullptr;
	Node* tail = nullptr;
};

void enqueue(Queue& q, int value) {
	Node* newNode = new Node{ value, nullptr };
	if (q.head == nullptr) q.head = q.tail = newNode;
	else { q.tail->next = newNode; q.tail = newNode; }
}

int dequeue(Queue& q) {
	if (q.head == nullptr) return -1;
	Node* temp = q.head;
	int value = temp->data;
	q.head = q.head->next;
	if (q.head == nullptr) q.tail = nullptr;
	delete temp;
	return value;
}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestEnqueueDequeue)
		{
			Queue testQueue;
			int testValue1 = 10;
			int testValue2 = 20;

			enqueue(testQueue, testValue1);
			enqueue(testQueue, testValue2);

			int result1 = dequeue(testQueue);
			int result2 = dequeue(testQueue);

			Assert::AreEqual(testValue1, result1);
			Assert::AreEqual(testValue2, result2);
			Assert::IsNull(testQueue.head);
		}

		TEST_METHOD(TestEmptyDequeue)
		{
			Queue emptyQueue;
			int result = dequeue(emptyQueue);
			Assert::AreEqual(-1, result);
		}
	};
}