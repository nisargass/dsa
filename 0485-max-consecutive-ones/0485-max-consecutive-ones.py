class Solution(object):
    def findMaxConsecutiveOnes(self, nums):
        
        count=0
        ans=0
        for i in nums:
            if i==1:
                count+=1
                ans=max(count,ans)
            if i==0:
                
                count=0
        return ans

        