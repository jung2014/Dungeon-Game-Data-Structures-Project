#include "PriorityQueue.hpp"
#include <limits.h>
using namespace std;

void swap(ItemInfo *a, ItemInfo *b)
{
	// TODO
	ItemInfo temp = *a;
	*a = *b;
	*b = temp;
}

/*
Constructor for our MinHeap implementation
*/
PriorityQ::PriorityQ()
{
	// TODO
	capacity = 5;
	currentSize = 0;
	heapArr = new ItemInfo[capacity];
 
}

PriorityQ::PriorityQ(int cap)
{
	currentSize = 0; 
	capacity = cap; 
	heapArr = new ItemInfo[capacity]; 
}

PriorityQ::~PriorityQ() 
{
    delete[] heapArr;  
    heapArr = nullptr;
    currentSize = 0;
    capacity = 0;
}

/*
Finds the parent of a node, given its index.
*/
int PriorityQ::parent(int index)
{
	// TODO
	int parentInd = (index - 1) / 2;
	return parentInd;
}

/*
Returns the left child of a node.
*/
int PriorityQ::leftChild(int index)
{
	// TODO
	int leftChildInd = (2 * index) + 1;
	return leftChildInd;
}

/*
Returns the right child of a node.
*/
int PriorityQ::rightChild(int index)
{
	// TODO
	int rightChildInd = (2 * index) + 2;
	return rightChildInd;
}

ItemInfo *PriorityQ::peek()
{
	// TODO
	if (currentSize <= 0)
	{
		return nullptr;
	}
	ItemInfo* top = &heapArr[0];
	return top;
}

void PriorityQ::heapify(int i)
{
	// TODO
	int currTopInd = i;
	int leftChildInd = leftChild(i);
	int rightChildInd = rightChild(i);
	bool swapped = false;

	if (heapArr[leftChildInd].damage > heapArr[currTopInd].damage && leftChildInd < currentSize)
	{
		currTopInd = leftChildInd;
		swapped = true;
	}
	if (heapArr[rightChildInd].damage > heapArr[currTopInd].damage && rightChildInd < currentSize)
	{
		swapped = true;
		currTopInd = rightChildInd;
	}
	if (swapped)
	{
		swap(heapArr[currTopInd], heapArr[i]);
		heapify(currTopInd);
	}
}

void PriorityQ::insertElement(ItemInfo item)
{
	// TODO
	if (currentSize + 1 <= capacity)
	{
		int insertedItemInd = currentSize;
		heapArr[currentSize] = item;
		currentSize++;
		bool correctPos = false;
		
		while (!correctPos)
		{
			if (insertedItemInd > 0 && heapArr[insertedItemInd].damage > heapArr[parent(insertedItemInd)].damage)
			{
				swap(heapArr[insertedItemInd], heapArr[parent(insertedItemInd)]);
				insertedItemInd = parent(insertedItemInd);
			}
			else
			{
				correctPos = true;
			}
		}
	}
}

/*
Prints the elements in the heap
*/
void PriorityQ::print()
{
	// TODO
	for (int i = 0; i < currentSize; i++)
	{
		cout << "\t" << "Item: " << heapArr[i].itemName << endl;
		cout << "\t" << "Damage: " << heapArr[i].damage << endl;
		cout << "\t" << "Comment: " << heapArr[i].comment << endl;
		cout << "\t" << "=================" << endl;
	}
}

// Optional function, use if you need to
void PriorityQ::popHelper(int i)
{
	// TODO
	if(currentSize > 0)
	{
		
		swap(&heapArr[i], &heapArr[currentSize-1]); 
		currentSize--; 


		while(i > 0 && heapArr[parent(i)].damage < heapArr[i].damage)
    	{
			swap(&heapArr[i], &heapArr[parent(i)]);
			i = parent(i);
    	}

		if(i < currentSize)
		{
			heapify(i);
		}
	}
}

// Method to remove max element (or root) from max heap
void PriorityQ::pop()
{
	// TODO
	popHelper(0); 
}

void PriorityQ::deleteKey(string item)
{

	for(int i = 0; i < currentSize; i++)
	{
		if(heapArr[i].itemName == item)
		{
			popHelper(i);
			break;
		}
	}
}
