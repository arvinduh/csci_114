#include <iostream>
#include <string>
#include <utility>

using namespace std;

struct Element {
    Element() : symbol(),name(),number(0),atomic_mass(0.0),type() {};
    Element(string sym, string n, int num, double mass, string t) : symbol(sym), name(n), number(num), atomic_mass(mass), type(t) {};
    string symbol; //e.g "H", "He"
    string name; //e.g "Hydrogen", "Helium"
    int number; //e.g 1, 2
    double atomic_mass; //e.g. 1.008, 4.0026
    string phase; //phase at room temp e.g gas, liquid, solid
    string type; //e.g. "transitional metals", "noble gas"
};

//prototype
size_t index_find(vector< pair<string, int> > index, string key);

int main(int argc, char* argv[])
{
	
}

size_t index_find(vector< pair<string, int> > index, string key)
{
    //implementation here
    return -1; //you need to replace this with your binary search implementation
}
