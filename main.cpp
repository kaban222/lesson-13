#include <iostream>
#include <cstring>
using namespace std;

class Array {
private:
    int* data;
    int size;
public:
    Array(int s = 0) {
        size = s;
        data = new int[size];
        for(int i = 0; i < size; i++) {
            data[i] = 0;
        }
    }
    
    Array(const Array& other) {
        size = other.size;
        data = new int[size];
        for(int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }
    
    ~Array() {
        delete[] data;
    }
    
    operator int() {
        return size;
    }
    
    int& operator[](int index) {
        return data[index];
    }
    
    Array& operator=(const Array& other) {
        if(this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            for(int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    
    void input() {
        cout << "Введите " << size << " элементов: ";
        for(int i = 0; i < size; i++) {
            cin >> data[i];
        }
    }
    
    void output() {
        for(int i = 0; i < size; i++) {
            cout << data[i] << " ";
        }
        cout << endl;
    }
};

class ElectronicDevice {
protected:
    char name[50];
    double memory;
    static double totalMemory;
    static int count;
public:
    ElectronicDevice(const char* n = "Unknown", double m = 0) {
        strcpy(name, n);
        memory = m;
        totalMemory += memory;
        count++;
    }
    
    virtual ~ElectronicDevice() {
        totalMemory -= memory;
        count--;
    }
    
    virtual void display() const {
        cout << "Устройство: " << name << ", Память: " << memory << " GB" << endl;
    }
    
    virtual double getEfficiency() const {
        return memory;
    }
    
    static double getAverageMemory() {
        if(count == 0) return 0;
        return totalMemory / count;
    }
    
    static int getCount() {
        return count;
    }
    
    double getMemory() const {
        return memory;
    }
};

double ElectronicDevice::totalMemory = 0;
int ElectronicDevice::count = 0;

class Smartphone : public ElectronicDevice {
private:
    double cameraMP;
public:
    Smartphone(const char* n = "Smartphone", double m = 64, double cam = 12)
        : ElectronicDevice(n, m), cameraMP(cam) {}
    
    void display() const {
        cout << "Смартфон: " << name << ", Память: " << memory
             << " GB, Камера: " << cameraMP << " MP" << endl;
    }
    
    double getEfficiency() const {
        return memory * (1 + cameraMP / 100);
    }
};

class Laptop : public ElectronicDevice {
private:
    double processorGHz;
public:
    Laptop(const char* n = "Laptop", double m = 256, double proc = 2.5)
        : ElectronicDevice(n, m), processorGHz(proc) {}
    
    void display() const {
        cout << "Ноутбук: " << name << ", Память: " << memory
             << " GB, Процессор: " << processorGHz << " GHz" << endl;
    }
    
    double getEfficiency() const {
        return memory * processorGHz;
    }
};

template <typename T>
class TemplateArray {
private:
    T* data;
    int size;
public:
    TemplateArray(int s = 0) {
        size = s;
        data = new T[size];
    }
    
    TemplateArray(const TemplateArray& other) {
        size = other.size;
        data = new T[size];
        for(int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }
    
    ~TemplateArray() {
        delete[] data;
    }
    
    operator int() {
        return size;
    }
    
    T& operator[](int index) {
        return data[index];
    }
    
    void input() {
        cout << "Введите " << size << " элементов: ";
        for(int i = 0; i < size; i++) {
            cin >> data[i];
        }
    }
    
    void output() {
        for(int i = 0; i < size; i++) {
            cout << data[i] << " ";
        }
        cout << endl;
    }
    
    TemplateArray& operator=(const TemplateArray& other) {
        if(this != &other) {
            delete[] data;
            size = other.size;
            data = new T[size];
            for(int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
};

int main() {
    cout << "=== Часть A: Класс Array ===" << endl;
    Array arr1(5);
    arr1.input();
    cout << "Размер массива: " << (int)arr1 << endl;
    cout << "Элементы: ";
    arr1.output();
    cout << "Элемент arr1[2] = " << arr1[2] << endl;
    arr1[2] = 100;
    cout << "После изменения arr1[2] = 100: ";
    arr1.output();
    
    cout << "\n=== Часть B: Иерархия ElectronicDevice ===" << endl;
    ElectronicDevice* devices[4];
    devices[0] = new Smartphone("iPhone 15", 128, 48);
    devices[1] = new Laptop("Dell XPS", 512, 3.2);
    devices[2] = new Smartphone("Samsung S24", 256, 50);
    devices[3] = new Laptop("MacBook Pro", 1024, 3.5);
    
    for(int i = 0; i < 4; i++) {
        devices[i]->display();
        cout << "Эффективность: " << devices[i]->getEfficiency() << endl;
    }
    
    cout << "Количество устройств: " << ElectronicDevice::getCount() << endl;
    cout << "Средняя память: " << ElectronicDevice::getAverageMemory() << " GB" << endl;
    
    for(int i = 0; i < 4; i++) {
        delete devices[i];
    }
    
    cout << "\n=== Часть C: Шаблонный класс TemplateArray ===" << endl;
    TemplateArray<int> intArr(4);
    cout << "Для типа int:" << endl;
    intArr.input();
    cout << "Размер: " << (int)intArr << endl;
    cout << "Элементы: ";
    intArr.output();
    
    TemplateArray<double> doubleArr(3);
    cout << "\nДля типа double:" << endl;
    doubleArr.input();
    cout << "Размер: " << (int)doubleArr << endl;
    cout << "Элементы: ";
    doubleArr.output();
    
    Smartphone phone1("Google Pixel", 128, 50);
    Laptop laptop1("HP Spectre", 512, 2.8);
    
    TemplateArray<ElectronicDevice*> deviceArr(2);
    deviceArr[0] = &phone1;
    deviceArr[1] = &laptop1;
    
    cout << "\nДля типа ElectronicDevice*:" << endl;
    for(int i = 0; i < (int)deviceArr; i++) {
        deviceArr[i]->display();
    }
    
    return 0;
}
