#include <iostream>

template <class T>

class vector{
    public:
        T* arr;
        int size;
    public:
        vector(int m){
            this->size = m;
            this->arr = new T[size];
        }
        int dotProduct(vector &v){
            T d = 0;
            for(int i=0; i<size; i++){
                d += this->arr[i] * v.arr[i];
            }
            return d;
        }
};

int main(){
    vector<float> v1(3);
    vector<float> v2(3);
    v1.arr[0] = 4.9;
    v1.arr[1] = 3.2;
    v1.arr[2] = 1.6;

    v2.arr[0] = 1.6;
    v2.arr[1] = 0.1;
    v2.arr[2] = 3.0;

    int a = v1.dotProduct(v2);

    std::cout << a << std::endl;

    return 0;
}