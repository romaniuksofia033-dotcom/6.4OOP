#include <iostream>
using namespace std;

template <class T>
class Queue
{
    T* data;
    int front;
    int rear;
    int count;
    int size;

public:
    // конструктор
    Queue(int newSize = 10);

    // конструктор копіювання
    Queue(const Queue&);

    // деструктор
    ~Queue();

    // додавання елемента
    void push(T value);

    // вилучення елемента
    T pop();

    // перевірка чи черга не порожня
    bool isEmpty();

    // оператор присвоєння
    Queue& operator=(const Queue&);

    // виведення
    template <class U>
    friend ostream& operator<<(ostream&, Queue<U>&);
};

// ======================
// Конструктор
// ======================

template <class T>
Queue<T>::Queue(int newSize)
{
    size = newSize;
    data = new T[size];

    front = 0;
    rear = -1;
    count = 0;
}

// ======================
// Конструктор копіювання
// ======================

template <class T>
Queue<T>::Queue(const Queue& q)
{
    size = q.size;
    data = new T[size];

    front = q.front;
    rear = q.rear;
    count = q.count;

    for (int i = 0; i < size; i++)
        data[i] = q.data[i];
}

// ======================
// Деструктор
// ======================

template <class T>
Queue<T>::~Queue()
{
    delete[] data;
}

// ======================
// Додавання елемента
// ======================

template <class T>
void Queue<T>::push(T value)
{
    if (count == size)
        throw exception("Queue is full!");

    rear = (rear + 1) % size;
    data[rear] = value;
    count++;
}

// ======================
// Вилучення елемента
// ======================

template <class T>
T Queue<T>::pop()
{
    if (isEmpty())
        throw exception("Queue is empty!");

    T value = data[front];

    front = (front + 1) % size;
    count--;

    return value;
}

// ======================
// Перевірка на порожність
// ======================

template <class T>
bool Queue<T>::isEmpty()
{
    return count == 0;
}

// ======================
// Оператор присвоєння
// ======================

template <class T>
Queue<T>& Queue<T>::operator=(const Queue& q)
{
    if (this != &q)
    {
        delete[] data;

        size = q.size;
        data = new T[size];

        front = q.front;
        rear = q.rear;
        count = q.count;

        for (int i = 0; i < size; i++)
            data[i] = q.data[i];
    }

    return *this;
}

// ======================
// Виведення черги
// ======================

template <class U>
ostream& operator<<(ostream& os, Queue<U>& q)
{
    if (q.isEmpty())
    {
        os << "Queue is empty" << endl;
        return os;
    }

    int index = q.front;

    for (int i = 0; i < q.count; i++)
    {
        os << q.data[index] << " ";
        index = (index + 1) % q.size;
    }

    os << endl;
    return os;
}

// ======================
// main()
// ======================

int main()
{
    try
    {
        Queue<int> Q(5);

        cout << "Adding elements:" << endl;

        Q.push(10);
        Q.push(20);
        Q.push(30);

        cout << Q << endl;

        cout << "Delete element: " << Q.pop() << endl;

        cout << "Queue after delete:" << endl;
        cout << Q << endl;

        if (!Q.isEmpty())
            cout << "Queue is not empty" << endl;
        else
            cout << "Queue is empty" << endl;

        // Інстанціювання для double
        Queue<double> DQ(3);

        DQ.push(1.5);
        DQ.push(2.7);

        cout << "Double queue:" << endl;
        cout << DQ << endl;
    }
    catch (exception e)
    {
        cerr << e.what() << endl;
    }

    system("pause");
    return 0;
}