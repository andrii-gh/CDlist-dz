#include <iostream>
#include "CDList.h"
using namespace std;

int main() {
    CDList<int> list;

    cout << "Adding elements" << endl;
    list.AddHead(3);
    list.AddHead(2);
    list.AddHead(1);
    list.AddTail(4);

    list.PrintLeftToRight();
    list.PrintRightToLeft();
    cout << endl;

    cout << "Removing head and tail" << endl;
    list.RemoveHead();
    list.RemoveTail();
    list.PrintLeftToRight();
    cout << endl;

    cout << "Insert before 3 and after 2" << endl;
    list.InsertBefore(3, 10);
    list.InsertAfter(2, 20);
    list.PrintLeftToRight();
    cout << endl;

    cout << "Remove by value (20)" << endl;
    list.Remove(20);
    list.PrintLeftToRight();
    cout << endl;

    cout << "Replace (10 -> 100)" << endl;
    int replaced = list.Replace(10, 100);
    cout << "Replaced elements count: " << replaced << endl;
    list.PrintLeftToRight();
    cout << endl;

    cout << "Reversing list" << endl;
    list.Reverse();
    list.PrintLeftToRight();
    cout << endl;

    cout << "Operators + and * test" << endl;
    CDList<int> list2;
    list2.AddTail(5);
    list2.AddTail(100);
    list2.AddTail(6);

    CDList<int> concat = list + list2;
    CDList<int> inter = list * list2;

    cout << "Concatenation: ";
    concat.PrintLeftToRight();

    cout << "Intersection: ";
    inter.PrintLeftToRight();
    cout << endl;

    cout << "Clearing" << endl;
    list.Clear();
    list.PrintLeftToRight();


}
