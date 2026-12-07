class Solution {
    int leftIdx = -1; 
    int rightIdx = -1; 

    public int leftIndex(int[]nums, int left, int right, int target) {
        if(left > right) {
            return leftIdx;
        }

        int mid = left + (right-left) / 2;

        if(nums[mid] == target) {
            leftIdx = mid; 
            return leftIndex(nums, left, mid-1, target);
        }
        else if(nums[mid] > target) {
            return leftIndex(nums, left, mid-1, target);
        } else {
            return leftIndex(nums, mid+1, right, target);
        }
    }

    public int rightIndex(int[]nums, int left, int right, int target) {
        if(left > right) {
            return rightIdx;
        }

        int mid = left + (right-left) / 2;

        if(nums[mid] == target) {
            rightIdx = mid; 
            return rightIndex(nums, mid+1, right, target);
        }
        else if(nums[mid] > target) {
            return rightIndex(nums, left, mid-1, target);
        } else {
            return rightIndex(nums, mid+1, right, target);
        }
    }
    public int[] searchRange(int[] nums, int target) {
        int[] ans = new int[2]; 
        int n = nums.length;
        
        ans[0] = leftIndex(nums, 0, n-1, target); 
        ans[1] = rightIndex(nums, 0, n-1, target); 

        return ans; 
    }
}