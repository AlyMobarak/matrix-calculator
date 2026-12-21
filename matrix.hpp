// Matrix class prototype.
#include <string>

using namespace std;
class Matrix {
  private:
    int rows, cols;
    float matrix[100][100];

  public:
    void populateFromString(string input);
    string getStringRepresentation();
};