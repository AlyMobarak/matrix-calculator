#include <iostream>
#include "matrix.hpp"
#include "complex.hpp"

Matrix Matrix::transpose() const
{
    if (!isValid())
    {
        return Matrix(-1, -1);
    } // check if the matrix is valid
    Matrix result(cols, rows);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result.set(j, i, get(i, j));
        }
    }
    return result;
}

Matrix Matrix::operator/(const Matrix &other) const
{
    if (!(rows > 0))
    {
        return Matrix(-1, -1);
    }
    if (!(isValid()&&other.isValid()&&(cols==other.getRows())))
    {
        return Matrix(-1, -1);
    }
    Matrix dummy = other.getInverse();
    if (!dummy.isValid())
    {
        return Matrix(-1, -1);
    }
    Matrix result = (*this) * dummy;
    return result;
}
Matrix Matrix::getInverse() const
{
    if (!((rows > 0) && (rows == cols)))
    {
        return Matrix(-1, -1);
    }
    if (!isValid())
    {
        return Matrix(-1, -1);
    }
    Matrix temp(rows, cols);
    Matrix Identity(rows, cols);
    for (int i = 0; i < rows; i++)
    {
        Identity.set(i, i, Complex(1, 0));
    }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            temp.set(i, j, matrix[i][j]); // because const won't give a permition to edit ~~matrix~~
        }
    }
    for (int i = 0; i < rows; i++)
    {

        if ((temp.get(i, i)).magnitude() < 1e-6)
        {
            int RowNum =-1 ; // RowNum =-1 as 0 is an existing number what if the first row has the zero 
            for (int r = i+1; r < rows; r++)
            {
                if (temp.get(r,i).magnitude()>=1e-6){
                    RowNum=r;
                    break;
                }
            }
            if (RowNum==-1){           
                return Matrix(-1,-1);
            }
            for (int k = 0; k < rows; k++)
            {
                Complex t = temp.get(i, k);
                temp.set(i, k, temp.get(RowNum, k));
                temp.set(RowNum, k, t);
                Complex l = Identity.get(i, k);
                Identity.set(i, k, Identity.get(RowNum, k));
                Identity.set(RowNum, k, l);
            }
        }
        Complex t = temp.get(i, i);  // used for storing the value that we will divide by 
        for (int k = 0; k < rows; k++)
        {
            temp.set(i, k, (temp.get(i, k) / t));
            Identity.set(i,k,(Identity.get(i,k)/t));
        }
        for (int r =0;r<rows;r++){
            if (r==i){
                continue;
            }
             Complex Zeroing =temp.get(r,i);
           for (int k= 0;k<rows ;k++){
            temp.set(r,k,(Complex(-1,0)*Zeroing*temp.get(i,k)+temp.get(r,k)));
            Identity.set(r,k,Complex(-1,0)*Zeroing*Identity.get(i,k)+Identity.get(r,k));
           }
        }
    }
    return Identity ;
}


