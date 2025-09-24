#include <stdio.h>
#include <string.h>

#define ARRAY_LENGTH(Arr) (sizeof(Arr)/sizeof(Arr[0]))

void merge_sorted_lists(int* list, int begin, int middle, int end) {
   int left_len = middle-begin+1;
   int right_len = end-middle;

   int temp_left[left_len];
   int temp_right[right_len];

   int i, j, k = 0;

   memcpy(temp_left,  list+begin, sizeof(temp_left));
   memcpy(temp_right, list+middle+1, sizeof(temp_right));

   for(i=0, j=0, k=begin; k <= end; k++) {
      if(i<left_len && (j >= right_len || temp_left[i] <= temp_right[j])) {
         list[k] = temp_left[i];
         i++;
      } else {
         list[k] = temp_right[j];
         j++;
      }
   }
}

void merge_sort_recursion(int* list, int begin, int end) {
   if(begin < end) {
      int middle = begin+(end-begin)/2;

      merge_sort_recursion(list, begin, middle);
      merge_sort_recursion(list, middle+1, end);

      merge_sorted_lists(list, begin, middle, end);
   }
}

void merge_sort(int* list, int len) {
   merge_sort_recursion(list, 0, len-1);
}

int main() {
   int list[] = {9, 4, 8, 1, 7, 0, 3, 2, 5, 6};
   int len = ARRAY_LENGTH(list);
   merge_sort(list, len);
   for(int i=0; i<len; i++) {
      printf("%d ", list[i]);
   }
   printf("\n");
   return 0;
}
