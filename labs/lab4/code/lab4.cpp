//
//  lab4.cpp
//  lab4
//
//  Created by Andrew Goodney on 2/9/25.
//

#include <iostream>
#include <vector>

void mac(double *a, double *b, double *c) { *a = *a + (*b * *c); }

void listinc(std::vector<int> v) {
  for (size_t i = 0; i < v.size(); i++) {
    v[i]++;
  }
}

void listinc_ref(std::vector<int> *v) {
  for (size_t i = 0; i < v->size(); i++) {
    (*v)[i]++;
  }
}

void print_vec(const std::vector<int> &v) {
  for (size_t i = 0; i < v.size(); i++) {
    std::cout << v[i];
    if (i < v.size() - 1) {
      std::cout << ", ";
    }
  }
}

int main(int argc, const char *argv[]) {
  // insert code here...
  int x = 10;
  double z = 0.1;

  int *p = &x;
  double *q = &z;

  std::cout << "Original\nx: " << x << "\nz: " << z << '\n'
            << "dereferencing p: " << *p << "\ndereferencing q: " << *q << '\n'
            << std::endl;

  // Will lead to a compilation error
  // p = &z;

  *p = 99;
  *q = 3.1415;

  std::cout << "Updated\nx: " << x << "\nz: " << z << '\n'
            << "dereferencing p: " << *p << "\ndereferencing q: " << *q << '\n'
            << std::endl;

  double a = 1.0;
  double b = 2.0;
  double c = 3.0;

  std::cout << "Original\na: " << a << "\nb: " << b << "\nc: " << c << '\n'
            << std::endl;

  mac(&a, &b, &c);

  std::cout << "After mac \na: " << a << "\nb: " << b << "\nc: " << c << '\n'
            << std::endl;

  std::vector<int> vec({1, 2, 3, 4});
  std::cout << "Original:\n";
  print_vec(vec);
  std::cout << "\n\n";

  std::cout << "By value:\n";
  listinc(vec);
  print_vec(vec);
  std::cout << "\n\n";

  std::cout << "By reference:\n";
  listinc_ref(&vec);
  print_vec(vec);
  std::cout << std::endl;

  return 0;
}
