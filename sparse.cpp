#include<iostream>
using namespace std;
class compact {
    int row;
    int col;
    int val;
public:
    void setdata(int r, int c, int v){
        row = r;
        col = c;
        val = v;
    }
    int getRow()  { return row; } // Getter for row
    int getCol()  { return col; } // Getter for column
    int getVal()  { return val; } // Getter for value
};
void inputarray(int arr[50][50], int r, int c) {
    cout << "Enter the elements of the matrix:" << endl;
    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            cin >> arr[i][j]; // Input matrix elements
        }
    }
}
void createcompact(int arr[50][50],int r, int c, compact comp[]) {
    int k = 0; // Counter for non-zero elements
    for(int i=0;i<r;i++) {
        for(int j=0;j<c;j++) {
            if(arr[i][j] != 0) { // Check for non-zero elements
                k++;
            }
        }
    }
    comp[0].setdata(r, c, k); // Store dimensions in the first element
    int s=1;
    for(int i = 0; i < r; i++) {
        for(int j = 0; j < c; j++) {
            if(arr[i][j] != 0) { // Check for non-zero elements
                comp[s].setdata(i,j,arr[i][j]); // Store in compact form
                s++;
            }
        }
    }
    // Optionally, you can return the count of non-zero elements or use it as needed
    
    
}
void add(compact a[], compact b[], compact result[]) {
    if(a[0].getRow() != b[0].getRow() || a[0].getCol() != b[0].getCol()) {
        cout << "Error: Dimensions do not match for addition." << endl;
        return;
    }

    int i = 1, j = 1, k = 1;

    while(i <= a[0].getVal() && j <= b[0].getVal()) {
        if(a[i].getRow() < b[j].getRow() || 
          (a[i].getRow() == b[j].getRow() && a[i].getCol() < b[j].getCol())) {
            result[k].setdata(a[i].getRow(), a[i].getCol(), a[i].getVal());
            i++; k++;
        } 
        else if(b[j].getRow() < a[i].getRow() || 
               (a[i].getRow() == b[j].getRow() && b[j].getCol() < a[i].getCol())) {
            result[k].setdata(b[j].getRow(), b[j].getCol(), b[j].getVal());
            j++; k++;
        } 
        else { // same position
            int sum = a[i].getVal() + b[j].getVal();
            if(sum != 0) {
                result[k].setdata(a[i].getRow(), a[i].getCol(), sum);
                k++;
            }
            i++; j++;
        }
    }

    // Remaining terms from A
    while(i <= a[0].getVal()) {
        result[k].setdata(a[i].getRow(), a[i].getCol(), a[i].getVal());
        i++; k++;
    }

    // Remaining terms from B
    while(j <= b[0].getVal()) {
        result[k].setdata(b[j].getRow(), b[j].getCol(), b[j].getVal());
        j++; k++;
    }

    // Set metadata
    result[0].setdata(a[0].getRow(), a[0].getCol(), k - 1);
}
void transpose(compact a[], compact result[]) {
    result[0].setdata(a[0].getCol(), a[0].getRow(), a[0].getVal()); // Set dimensions for transposed matrix
    for(int i = 1; i <= a[0].getVal(); i++) {
        result[i].setdata(a[i].getCol(), a[i].getRow(), a[i].getVal()); // Swap row and column
    }
    for(int i=1;i<result[0].getVal();i++) {
        for(int j=1;j<=result[0].getVal()-i;j++) {
            if(result[j].getRow() > result[j+1].getRow() || 
              (result[j].getRow() == result[j+1].getRow() && result[j].getCol() > result[j+1].getCol())) {
                // Swap if not in order
                compact temp = result[j];
                result[j] = result[j+1];
                result[j+1] = temp;
            }
        }
    }
}
    
void printcompact(compact comp[], int k) {
    cout << "Row\tColumn\tValue" << endl;
    for(int i = 0; i <= k; i++) {
        // Assuming compact class has getters for row, col, and val
        cout << comp[i].getRow() << "\t" << comp[i].getCol() << "\t" << comp[i].getVal() << endl;
    }
}
int main() {
    int arr1[50][50],arr2[50][50]; // Arrays to hold the input matrices
    
    
    int r1, c1;
    cout << "Enter the number of rows and columns: ";
    cin >> r1 >> c1; // Input dimensions of the matrix
    cout << "Input first matrix:" << endl;
    inputarray(arr1, r1, c1); // Input the matrix elements   
    
    int r2, c2;
    cout << "Enter the number of rows and columns: ";
    cin >> r2 >> c2; // Input dimensions of the second matrix
    cout << "Input second matrix:" << endl;
    inputarray(arr2, r2, c2); // Input the second matrix elements
    
    compact comp1[2500],comp2[2500],comp3[2500],t1[2500],t2[2500]; // Array to hold compact representation

    createcompact(arr1, r1, c1, comp1); // Create compact representation for first matrix
    createcompact(arr2, r2, c2, comp2); // Create compact representation for second matrix
    cout << "Compact representation of first matrix:" << endl;
    printcompact(comp1, comp1[0].getVal()); // Print the compact representation
    cout << "Compact representation of second matrix:" << endl;
    printcompact(comp2, comp2[0].getVal()); // Print the compact representation
    add(comp1, comp2, comp3); // Add the two compact matrices
    cout << "Result of addition:" << endl;
    printcompact(comp3, comp3[0].getVal()); // Print the result of addition
    cout << "Transpose of first matrix:" << endl;
    transpose(comp1, t1); // Transpose the first compact matrix
    printcompact(t1, t1[0].getVal()); // Print the transposed matrix
    cout << "Transpose of second matrix:" << endl;
    transpose(comp2, t2); // Transpose the second compact matrix
    printcompact(t2, t2[0].getVal()); // Print the transposed matrix

    cout << "\nSize of one compact element: " << sizeof(compact) << " bytes" << endl;
    int sizearr1 = sizeof(arr1);
    int sizearr2 = sizeof(arr2);
    int size1 = (comp1[0].getVal() + 1) * sizeof(compact);
    int size2 = (comp2[0].getVal() + 1) * sizeof(compact);
    int size3 = (comp3[0].getVal() + 1) * sizeof(compact);
    int sizeT1 = (t1[0].getVal() + 1) * sizeof(compact);
    int sizeT2 = (t2[0].getVal() + 1) * sizeof(compact);

    cout << "Memory Usage Report (in bytes):" << endl;
    cout << "Array 1(Original): " << sizearr1 << endl;
    cout << "Array 2(Original): " << sizearr2 << endl;
    cout << "Matrix 1 (compact): " << size1 << endl;
    cout << "Matrix 2 (compact): " << size2 << endl;
    cout << "Added matrix: " << size3 << endl;
    cout << "Transpose of Matrix 1: " << sizeT1 << endl;
    cout << "Transpose of Matrix 2: " << sizeT2 << endl;


    return 0;
}