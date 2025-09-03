### CSCI 114 Spring 2025 Lab 1

In this lab we will get practice performing basic input and output (keyboard and terminal) while using the string, vector and map data types.

To get started use Github desktop to pull the latest updates to your CSCI 114 repository. This should give you a `lab1` folder with an Xcode project inside.

#### Updating the Xcode project

In order to get our projects `DerivedData` folder in the correct location, we need to make a small change to the Xcode project once you open it.

Goto to "File->Project Settings" in the menu. You should see the window below. Change the "Derived Data" drop-down to "Project-relative Location". Click "Done". Now you'll be able to find your executable (if necessary).

![image-20250120125817798](./img/image-20250120125817798.png)

#### Working With Vectors

For this task you will get some practice with vectors and printing to `cout`. As we know, there is no default pretty-print function for vectors in C++, but we can write one! In the `lab1.cpp` file inside the project you can see the following function skeleton:

```c++
template <typename ValueType>
void print(const vector<ValueType>& v)
{
    
}
```

Don't worry about the `template` stuff just yet, we'll get to that later in the semester. tl;dr it lets us write this function to take a vector that holds *any* type, because, remember in C++ we have to specify the *type* of the data that our vector holds.

Before we finish this function, work inside of `main()` to create a `vector` that can hold `int` . Initialize this `vector` with the numbers 1 to 10. You can do that with something like:

```c++
vector<TYPE>  v({init1, init2, init3...});
```

Here `TYPE` is the type you need. Like `int` or `double` or `string`. The initial values `init1`, `init2`, `init3` should be replaced with values like `1`,`2`,`3` and so on.

Write a for-loop that prints out the values in the vector on one line seperated by commas.

Having to write a for-loop every time you want to print a vector is a pain. Leave your for-loop in your code, but now try to implement the same for-loop inside the `print()` function for the vector. For the function, we want to pretty print, so we should start with a `[` bracket, end with a `]` bracket and we don't want an extra comma after the last item. This means the code in the body of your loop will need to do something different when it is on the last item. If correct printing a vector should look like:

```shell
[1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
```

Now, we need to see if this code will work with a vector that holds `string`. Create an empty vector that can hold strings (`vector<string>`). Write a while-loop that prompts and reads in words from the user until the user enters `-1`. Then use the `print()` function to verify it works with strings as well.

Research the `sort()` function from `#include <algorithm>`. Print out the words in sorted order.

#### Working with Maps

Now let's get some practice with maps. Create an empty map where the keys are strings and the values are ints (`map<string, int>`). Write a while loop that prompts the user for the name and age of someone. You should read both the name and age with one `cin` line:`cin >> name >> age`. Use the name as the key for your map and the age as the value. The loop should run until the user enters `end 0` as the name and age.

Write a for-loop to print out all of they key-value pairs in your map. In C++ we can use this piece of code, which is very similar to the Python version:

```c++
//m is our map variable
for (const auto& [key, value] : m)
{
  //now on each iteration key will be key and value will be the value
}
```

Use this type of for-loop to print out the keys and values of your map on one line.

Similar to the `vector`, now we want to implement this function so we don't have to write the for-loop everytime we need to print a map:

```c++
template <typename KeyType, typename ValueType>
void print(const map<KeyType, ValueType>& m)
{
    
}
```

Complete this function using the same type of for-loop. We're going to imitate the format Python uses. In order to get it to print out correctly without the trailing comma, we'd like to know when we're on the last iteration, however we can't do that in C++. So, think about how if we move the comma printing to the beginning of the loop, but skip it the first time, we'll get the correct result. We can implement this will one extra variable of type `bool`. A correct implementation (for three keys) should output:

```shell
{key1: value1, key2: value2, key3: value3}
```

#### Working with Strings

If you've completed to here, then you've already had some practice with strings because we've used them already! However, let's get a little more practice.

First, add a function to your code with the signature `string myreverse(string input)` that returns the input string reversed.

Write a while-loop that asks the user for a word and read in that word from `cin` (e.g. `cin >> word`). Print out a message that says "Your word reversed is: {reversed word} and has X number of letters and {is}{is not} a palindrome." Replace {reversed word} with the word the user input, but reversed and X with the number of letters in the word and {is}{is not} with "is" or "is not" depending on if the string is a palindrome. Hint: can you use your `myreverse()` function to detect a palindrome? The loop should stop when the user enters "end".

