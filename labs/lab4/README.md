### CSCI 114 Lab 4 Exploring Pointers and Pass by reference

This lab will give you some practice with pointers and pass-by-reference. The lab has a starter `.cpp` file for you to use. The lecture slides on pointers will be helpful for this lab!

#### Exploring Pointers

For this part we want to get practice with the "Variable, Pointer, Link, Dereference" steps desribed in the slides. A screen shot is included here:

<img src="./img/image-20250209132504251.png" alt="image-20250209132504251" style="zoom:50%;" />

In the `main()` function declare a variable of type `int` and one of type `double` (the names are up to you, but I'll use `x` and `z` respectively).

Give `x` and `z` an initial value.

Declare a variable of type `int*` (I'll call mine `p`) and a variable of type `double*` (I'll call mine `q`).

Write the code to print out the value of `x` and `z`.

Now, as an experiment, write the code to dereference `p` and `q`, printing out the values of **what they point to**:

```c++
cout << "Dereferencing p: " << *p << " dereferencing q: " << *q << endl;
```

Now, run your code. What happens? Did it crash (it should!)

We (purposely) forgot the **link** step above. We need to link `p` and `q` so that they point to `x` and `y`. Add the following code *before* the `cout` we wrote above:

```c++
p = &x;
q = &z;
```

Here we see we're using the `&` operator to get the address of `x` and the address of `z`. What would happen if we tried to write `p = &z`? After we add this code, we have implemented all of the steps above.

Can you use dereferencing to update a value?

Add the following code after the `cout`:

```C++
*p = 99;
*q = 3.1415;
```

Now add a copy of the `cout` line. What happened?

Here we can see that by working with pointers we can both dereference to get a value, and we can dereference to update a value. Dereferencing full access to a variable through it's address.

#### Pass by reference

A primary purpose for pointers is to implement **pass-by-reference**, because in C++ we normally only get **pass-by-value**. With pass-by-reference we are able to pass a variable to a function without making a copy. We can also use pointers to return values from a function.

Add the following function to your code:

```c++
void mac(double* a, double* b, double* c)
{
  //implement multiply and accumulate operation
}
```

The MAC (multiply and accumulate) operation is a common in digitial signal processing and machine learning. It performs the following math:

```
a = a + (b * c)
```

Your function is taking the input parameters by reference so you'll need to use proper de-referencing syntax to implement the operation.

Once you finished this function, declare some variables in main of type `double` and test this function. What operator will you need to use in order to pass your variables by pointer to your `mac()` function?

#### Pass by reference and Python

Run the following code in your favorite Python environment:

```python
def listinc(thelist):
    for i in range(0,len(thelist)):
        thelist[i] = thelist[i] + 1
    
if __name__ == '__main__':
    mylist = [1, 2, 3, 4]
    listinc(mylist)
    print(mylist)
```

Does the result surprise you? In Python objects are passed to functions by reference. If we run the following code in C++, what happens:

```c++
#include <iostream>
#include <vector>

using namespace std;

void listinc(vector<int> v)
{
    for(size_t i = 0; i < v.size(); i++)
    {
        v[i]++;
    }
}
    
int main(int argc, char* argv[])
{
    vector<int> vec({1, 2, 3, 4});
    listinc(vec);
    for(size_t i = 0; i < vec.size(); i++)
    {
        cout << vec[i] << endl;
    }
}
```

The result should not surprise us!

To get more practice, add the `listinc()`  function to your lab 4 code, but modify it to take the vector by pointer. Also modify the code using proper dereferencing so that the code will modify the vector passed in.

Add some code to your `main()` to test this new function. Can you declare a `vector<int>` in main and have if modified by the `listinc()` function?

##### Final note 

Using pointers for pass-by-reference ends up adding some messy syntax (lots of `*` and `&` operators). Later in the semester we're going to learn a better way to implement pass-by-reference that has much cleaner syntax!