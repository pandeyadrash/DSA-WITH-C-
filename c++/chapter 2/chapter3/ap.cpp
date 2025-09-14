#include<iostream>
using namespace std;
int main()
{
    int n;
    cout<<"enter n :"<<endl;
    cin>>n;
    // 1 2 3 4 5 6 7........
    // for( int i=1; i<=2*n-1; i+=2){
    //     cout <<i<< endl;
    // }
    // 4 7 10 13 15...
    // for(int i=4;i<=3*n+1;i+=3){
    //     cout<<i<<" ";
    // }
    int a= 4;
    for(int i=1; i<=n; i++){
        cout<<a<<" ";
        a = a+3;

    }

}