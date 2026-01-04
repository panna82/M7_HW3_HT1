#include <iostream>
#include <future>
#include <random>


void min(int* arr1, int first, int last, std::promise<int> pr)
{
    int min = arr1[first];
    int ind = first;
    for (int i = first + 1; i < last; i++)
    {
        if (arr1[i] < min) 
        {
            min = arr1[i];
            ind = i;
        }
    } 
    pr.set_value(ind);

}


int main()
{
    int ind_min,g;
    int a;
    int* arr1 = new int[10];

    for (int i = 0; i < 10; i++)
    {
        arr1[i] = std::rand() % 100;
        std::cout << arr1[i] << " ";
    }
    std::cout << std::endl;

    for (int i = 0; i < 10; i++)
    {
        std::promise<int> pr;
        std::shared_future<int> fut = pr.get_future();

        a = arr1[i];
        auto res1 = std::async(min, std::ref(arr1), i, 10, std::move(pr));

        fut.wait();

        ind_min = fut.get();

        pr.~promise();


        arr1[i] = arr1[ind_min];
        arr1[ind_min] = a;

        //for (int i = 0; i < 10; i++)

       // {
       //     std::cout << arr1[i] << " ";
      //  }
        //std::cout << std::endl;
    }

    std::cout<<std::endl;

    for (int i = 0; i < 10; i++)
    {
        std::cout << arr1[i] << " ";
    }

}



