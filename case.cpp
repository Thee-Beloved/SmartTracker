#include <iostreams>
using namespace std;
    int main()
    int marks;
    grade char;

    {
        int marks;
        cout<<"Enter your mark"<<endl;
        cin>> marks;

        if (marks >90 && marks <=100)
        cout<<"your grade is A"<<endl;
        else 
        switch (marks/5)
        {
            
            case 1:
                grade = 'A';
                break;
            case 2:
                grade = 'B';
                break;
            
            case 3:
                grade = 'C';
                break;
            
            case 4:
                grade = 'D';
                break;
            default:
                grade = 'E';
        }
    }