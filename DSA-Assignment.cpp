/*
 * Data Structures and Algorithms 
 * Name: Hafiz Muhammad Ahmad Sajid
 * ID:   S2025376023
 * Submitted to :Dr.Sadaf Jabeen
 */

#include<iostream>
using namespace std;

// =========================
// Q1 - Arrays and Searching
// =========================

// Q1.A.1
/*
 * contiguous memory means all array elements sit next to each other in RAM
 * because of this we can directly jump to any index using:
 * address = base + index * element_size
 * so access is always O(1) no matter how big the array is
 */

// Q1.A.2
/*
 * memory leak happens when we allocate heap memory but never free it
 * example:
 *   void load(){
 *     int* arr = new int[500];
 *     return; // delete[] arr forgot
 *   }
 * each call wastes memory and it never comes back
 */

// Q1.A.3
/*
 * static array: size fixed when we write the code -- int arr[10];
 * dynamic array: size decided at runtime -- int* arr = new int[n];
 * static size matters because stack memory is limited
 * too big a static array = stack overflow
 */

// Q1.A.4
/*
 * array gives O(1) because address is calculated directly with a formula
 * linked list nodes are scattered in memory, no formula works
 * have to start from head and follow pointers one by one -- O(n)
 */

// search for key, return index if found else -1
int linearSearch(int arr[], int SIZE, int key) {
	for(int i=0; i<SIZE; i++) {
		if(arr[i]==key) return i;
	}
	return -1;
}

// find max and min both in one loop only
void findMaxMin(int arr[], int SIZE, int &MAX, int &MIN) {
	MAX=arr[0];
	MIN=arr[0];
	for(int i=1; i<SIZE; i++) {
		if(arr[i]>MAX) MAX=arr[i];
		if(arr[i]<MIN) MIN=arr[i];
	}
}

// =====================
// Q2 - Bubble Sort
// =====================

// Q2.A.1
/*
 * we compare two neighbors and swap if wrong order
 * biggest value keeps moving right after each pass
 * named bubble sort because large values slowly move up to end
 */

// Q2.A.2
/*
 * worst: O(n^2) reverse sorted array
 * average: O(n^2)
 * best: O(n) only if we use a flag to stop when no swap happens in a pass
 */

// Q2.A.3
/*
 * both are O(n^2) but bubble sort can exit early if data is nearly sorted
 * selection sort always does full comparisons, fewer swaps though
 * use bubble when data is almost sorted
 * use selection when swapping is expensive
 */

// prints array after every pass, swap count returned via reference
void bubbleSort(int arr[], int SIZE, int &swaps) {
	swaps=0;
	for(int i=0; i<SIZE-1; i++) {
		bool sw=false;
		for(int j=0; j<SIZE-1-i; j++) {
			if(arr[j]>arr[j+1]) {
				int t=arr[j];
				arr[j]=arr[j+1];
				arr[j+1]=t;
				swaps++;
				sw=true;
			}
		}
		cout<<"pass"<<i+1<<": ";
		for(int k=0; k<SIZE; k++) cout<<arr[k]<<" ";
		cout<<endl;
		if(!sw) {
			cout<<"no swap so stopped early"<<endl;
			break;
		}
	}
}

// ======================
// Q3 - Binary Search
// ======================

// Q3.A.1
/*
 * array must be sorted before using binary search
 * if not sorted, when we pick mid and go left or right, the key might be
 * in the wrong half and we will miss it completely
 */

// Q3.A.2
/*
 * arr={2,5,8,12,16,23,38,45} key=23
 *
 * low=0 high=7 mid=3, arr[3]=12, 23>12 so low=4
 * low=4 high=7 mid=5, arr[5]=23, found at index 5
 */

// Q3.A.3
/*
 * linear is O(n) checks one by one
 * binary is O(log n) keeps halving the range
 * for very large arrays binary is way faster
 * but array has to be sorted first
 */

// iterative binary search, also counts steps taken
int binarySearch(int arr[], int SIZE, int key, int &steps) {
	int low=0, high=SIZE-1;
	steps=0;
	for(; low<=high ;) {
		steps++;
		int mid=low+(high-low)/2;
		if(arr[mid]==key) return mid;
		if(arr[mid]<key) low=mid+1;
		else high=mid-1;
	}
	return -1;
}

// ============================
// Q4 - Complexity Analysis
// ============================

// Q4.A.1
/*
 * Big O tells us how runtime grows as input size n increases
 * we dont use seconds because that depends on the machine
 * Big O works the same regardless of hardware
 */

// Q4.A.2
/*
 * think of it like a delivery estimate
 * Big O -- "package arrives in at most 5 days" (worst case)
 * Big Omega -- "arrives in at least 1 day" (best case)
 * Big Theta -- "always arrives in exactly 3 days" (tight bound, best=worst)
 */

// Q4.A.3
/*
 * fastest to slowest for large n:
 * O(1) < O(log n) < O(n) < O(n log n) < O(n^2)
 */

// Q4.A.4
/*
 * space complexity = how much extra memory algorithm uses
 * if function makes a temp array of size n, space is O(n)
 * grows with input so its linear
 */

// Q4.A.5
/*
 * wrong. faster hardware only helps by a constant factor
 * O(n^2) vs O(n log n) -- at large n the slower algorithm loses badly
 * no matter how fast the machine is, bad algorithm will eventually lose
 */

// nested loop -- O(n^2)
// outer n times, inner n times = n*n total
void nestedLoop(int arr[], int n) {
	for(int i=0; i<n; i++) {
		for(int j=0; j<n; j++) {
			int x=arr[i]+arr[j];
			(void)x;
		}
	}
}

// single loop O(n)
void singleLoop(int arr[], int n) {
	for(int i=0; i<n; i++) {
		int r=arr[i]*2;
		(void)r;
	}
}

// check every element of A exists in B -- O(n^2)
// if B was stored in unordered_set it would be O(n) instead
bool allInB(int A[], int B[], int n) {
	for(int i=0; i<n; i++) {
		bool ok=false;
		for(int j=0; j<n; j++) {
			if(A[i]==B[j]) {
				ok=true;
				break;
			}
		}
		if(!ok) return false;
	}
	return true;
}

// ==========================
// Q5 - Singly Linked List
// ==========================

// Q5.A.1
/*
 * linked list is a chain of nodes, each node has data and a pointer to next
 * array is contiguous in memory so index access is O(1)
 * linked list nodes are scattered so we traverse from head each time -- O(n)
 */

// Q5.A.2
/*
 * insert at head: O(1) -- just update head pointer, no traversal
 * insert at tail: O(n) -- have to walk till last node
 * delete by value: O(n) -- have to find the node first
 */

// Q5.A.3
/*
 * if we remove a node without calling delete, memory stays allocated
 * but nothing points to it anymore -- this is a memory leak
 * fix: save the pointer, relink, then delete saved pointer
 */

struct Node {
	int data;
	Node* next;
	Node(int val): data(val), next(nullptr) {}
};

class LinkedList {
private:
	Node* head;
public:
	LinkedList(): head(nullptr) {}

	void insertAtHead(int val) {
		Node* nd=new Node(val);
		nd->next=head;
		head=nd;
	}

	void insertAtTail(int val) {
		Node* nd=new Node(val);
		if(head==nullptr) {
			head=nd;
			return;
		}
		Node* cur=head;
		for(; cur->next!=nullptr;) cur=cur->next;
		cur->next=nd;
	}

	void display() {
		if(head==nullptr) {
			cout<<"list empty"<<endl;
			return;
		}
		Node* cur=head;
		for(; cur!=nullptr; cur=cur->next) {
			cout<<cur->data;
			if(cur->next!=nullptr) cout<<" -> ";
		}
		cout<<"->NULL"<<endl;
	}

	void deleteByValue(int val) {
		if(head==nullptr) {
			cout<<"list empty"<<endl;
			return;
		}
		if(head->data==val) {
			Node* tmp=head;
			head=head->next;
			delete tmp;
			cout<<"deleted:"<<val<<endl;
			return;
		}
		Node* prv=head;
		Node* cur=head->next;
		for(; cur!=nullptr; prv=cur,cur=cur->next) {
			if(cur->data==val) {
				prv->next=cur->next;
				delete cur;
				cout<<"deleted "<<val<<endl;
				return;
			}
		}
		cout<<val<<"not found"<<endl;
	}

	~LinkedList() {
		Node* cur=head;
		for(; cur!=nullptr;) {
			Node* nxt=cur->next;
			delete cur;
			cur=nxt;
		}
	}
};

// ==============
// main
// ==============

int main() {

	// Q1->arrays and searching->
	cout<<"Q1->arrays and searching->"<<endl;
	int arr1[]= {4,15,7,23,1,9,42,18,6,30};
	int SIZE1=10;

	int pos=linearSearch(arr1,SIZE1,42);
	if(pos!=-1) cout<<"42found at inde"<<pos<<endl;
	else cout<<"42 not found"<<endl;

	int MAX,MIN;
	findMaxMin(arr1,SIZE1,MAX,MIN);
	cout<<"max:"<<MAX<<"min:"<<MIN<<endl;

	// Q2->bubble sort->
	cout<<"\nQ2->bubble sort->"<<endl;
	int arr2[]= {64,34,25,12,22,11,90};
	int SIZE2=7;
	cout<<"before:";
	for(int i=0; i<SIZE2; i++) cout<<arr2[i]<<" ";
	cout<<endl;
	int swaps=0;
	bubbleSort(arr2,SIZE2,swaps);
	cout<<" total swaps:"<<swaps<<endl;

	// Q3->binary search->
	cout<<"\nQ3->binary search->"<<endl;
	int arr3[]= {2,5,8,12,16,23,38,45,56,72};
	int SIZE3=10;
	int steps=0;

	int res=binarySearch(arr3,SIZE3,56,steps);
	if(res!=-1) cout<<"56found at index"<<res<<" steps:"<<steps<<endl;
	else cout<<"56not found,steps: "<<steps<<endl;

	res=binarySearch(arr3,SIZE3,99,steps);
	if(res!=-1) cout<<"99 found at index "<<res<<" steps:"<<steps<<endl;
	else cout<<"99 not found, steps: "<<steps<<endl;

	// Q4->complexity analysis->
	cout<<"\nQ4->complexity analysis->"<<endl;
	int A[]= {1,2,3,4,5};
	int B[]= {3,4,5,6,7};
	int n=5;
	nestedLoop(A,n);
	singleLoop(A,n);
	cout<<"all of A in B?"<<(allInB(A,B,n)?"yes":"no")<<endl;  //also known as terary condition

	// Q5->singly linked list->
	cout<<"\nQ5->singly linked list->"<<endl;
	LinkedList lst;
	lst.insertAtTail(10);
	lst.insertAtTail(20);
	lst.insertAtHead(5);
	lst.insertAtTail(30);
	lst.insertAtHead(1);
	cout<<"list: ";
	lst.display();
	lst.deleteByValue(20);
	cout<<"after delete20:";
	lst.display();
	lst.deleteByValue(99);
	cout<<"final:";
	lst.display();

	return 0;
}

// GitHub: https://github.com/YourUsername/DSA-Assignments