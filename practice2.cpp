#include<iostream>
#include<string>
using namespace std;

class Matrix{
    private:
    double **grid;
    int rows , cols ;
    public:
    Matrix(int r , int c ):rows(r),cols(c){ 
        int i , j ;
        
    grid=new double*[rows];
    for(i=0 ; i<rows ; i++){
        grid[i]=new double [cols];
    }
    for(i=0 ;i<rows ; i++){
        for(j=0 ; j<cols ; j++){
            grid[i][j]=0.0 ;
        }
    }
    }
    // Deep Copy Constructor
    Matrix (const Matrix &obj ){
        rows=obj.rows ;
        cols=obj.cols;
        int i , j ;
        grid=new double *[rows];
        for(i=0 ; i<rows ; i++){
            grid[i]=new double[cols];
        }
        for(i=0 ; i<obj.rows ; i++){
            for(j=0 ; j<obj.cols ; j++){
             grid[i][j]=obj.grid[i][j]+5;   
            }
        }
    }
    // == operator
    Matrix &operator=(const Matrix &m2){
        if(this==&m2)
        return *this ;
        else {
        cout<<"Matrices Don't Match!"<<endl;
        return ;
    }
}
   // + operator
   Matrix operator+(Matrix &m2){
    int i , j ;
    Matrix temp(0.0,0.0);
    for(i=0 ; i<this->rows ; i++){
        for(j=0 ; j<this->cols ; j++){
            if(temp.grid[i][j]==m2.grid[j][i]){
                temp.grid[i][j]+=m2.grid[i][j];
            }
        }
    }
    return temp;
   }
   // * Operator
   Matrix operator*(Matrix &m2){
    int i , j ;
    Matrix temp(0.0 , 0.0) ;

    for(i=0 ; i<this->rows ; i++){
        for(j=0 ; j<this->cols ; j++){
            if(j==i){
           grid[i][j]=temp.grid[i][j]+m2.grid[i][j];
            }
        }
    }
    return temp ;
   }
      void Display();
    
    ~Matrix(){
        int i  ;
        cout<<"Destructor Is Called"<<endl;
        for(i=0 ; i<rows ; i++){
            delete [] grid[i];
        }
        delete []grid;
    }
};
// Display function
void Matrix::Display(){
    int i , j ;
    for(i=0 ; i<this->rows ; i++){
        for(j=0 ; j<this->cols ; j++){
            cout<<" "<<grid[i][j]<<" " ;
        }
        cout<<endl;
    }
}
int main(){
    int r , c ;
    cout<<"Enter no of Rows : ";
    cin>>r;
      cout<<"Enter no of Cols : ";
    cin>>c;
    Matrix m1(r,c);
    Matrix m2=m1 ;
    
    cout<<endl;

    
    Matrix m3=m1+m2;
    m3.Display();
    Matrix m4=m1*m2;
    m4.Display();

    return 0 ;
}