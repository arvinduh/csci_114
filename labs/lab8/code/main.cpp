/*

*/

#include <iostream>
#include <vector>

#include <dlib/clustering.h>
#include <dlib/rand.h>

using namespace std;
using namespace dlib;

int main()
{
    // Here we declare that our samples will be 4 dimensional column vectors.
    typedef matrix<double,4,1> sample_type;
    
    std::vector<sample_type> samples;
    std::vector<sample_type> centers;
    
    ifstream ifile("iris.tsv");
    string temp;
    //throw away header
    getline(ifile, temp);
    
    //Add your code here
    
}



