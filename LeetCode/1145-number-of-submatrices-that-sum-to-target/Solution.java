class Solution {
    public int numSubmatrixSumTarget(int[][] matrix, int target) {

        int rows = matrix.length; 
        int cols = matrix[0].length; 

        int[][] subSum = new int[rows][cols];


        // calculating the submatrixSum matrix. for each index, this will store the prefixsum of both row & col matrix. 
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {

                int top = 0; 
                int topLeft = 0; 
                int left = 0;

                if(i > 0) {
                    top = subSum[i-1][j]; 
                }

                if(j > 0 ) {
                    left = subSum[i][j-1];
                } 

                if(i > 0 && j > 0) {
                    topLeft = subSum[i-1][j-1];
                }

                subSum[i][j] = matrix[i][j] + top + left - topLeft; 
            }
        }

        int ans = 0; 

        // We need r1, r2, c1, c2 to get the smaller matrixes. 
        for(int r1 = 0; r1 < rows; r1++) {
            for(int r2 = r1; r2 < rows;  r2++) {
                for(int c1 = 0; c1 < cols; c1++) {
                    for(int c2 = c1; c2 < cols; c2++) {
                        int top = 0; 
                        int left = 0; 
                        int topLeft = 0; 

                        if(r1 > 0) {
                            top = subSum[r1-1][c2];
                        }
                        if(c1> 0) {
                            left = subSum[r2][c1-1];
                        }

                        if(r1 > 0 && c1 > 0) {
                            topLeft = subSum[r1-1][c1-1]; 
                        }

                        int currSum = subSum[r2][c2] - top - left + topLeft; 

                        if(currSum == target) ans++; 
                    }
                }
            }
        }

        return ans; 

    }
}