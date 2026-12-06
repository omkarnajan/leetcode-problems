#include <algorithm>
class Solution {
public:
    int ansL = -1;
    int ansR = -1;
    int searchL(vector<int>&nums, int target, int start, int end){
        
        if(end < start){
            return ansL;
        }
        
        int mid = start + (end-start)/2 ;

        if(nums[mid] == target ){
            ansL = mid;
            return searchL(nums,target, start, mid-1);
        }else if(nums[mid]  > target ){
            return searchL(nums,target,start, mid-1);
        }
        return searchL(nums,target,mid+1, end);
        
    }

    int searchR(vector<int>&nums, int target, int start, int end){
        
        if(end < start){
            return ansR;
        }
        
        int mid = start + (end-start)/2;

        if(nums[mid] == target ){
            ansR = mid;
            return searchR(nums,target,mid+1, end);
        }else if(nums[mid]  > target ){
            return searchR(nums,target,start, mid-1);
        }
        return searchR(nums,target,mid +1, end);
        
    }
    vector<int> searchRange(vector<int>& nums, int target) {
        vector<int> index(2,-1);
        index[0] =  searchL(nums,target,0,nums.size()-1);
        index[1] = searchR(nums,target,0,nums.size()-1);
        return index;
    }
};