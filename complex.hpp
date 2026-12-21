// Complex class prototype.
#include <string>

using namespace std;
class Complex {
  private:
    float real, imj;

  public:
    void populateFromString(string input);
    string getStringRepresentation();
};