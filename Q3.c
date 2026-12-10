#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Book
{
 int id;
 char title[100];
 float price;
 int quantity;
};
struct Book *allocateBooks(int n)
{
 return (struct Book *)malloc(n * sizeof(struct Book));
}
void inputBooks(struct Book *books, int n)
{
 int i;
 for (i = 0; i < n; i++)
 {
 printf("\nBook %d:\n", i + 1);
 printf("ID: ");
 scanf("%d", &books[i].id);
 printf("Title: ");
 scanf(" %99[^\n]", books[i].title); /* title may contain spaces */
 printf("Price (Rs.): ");
 scanf("%f", &books[i].price);
 printf("Quantity: ");
 scanf("%d", &books[i].quantity);
 }
}
void displayBooks(struct Book *books, int n)
{
 int i;
 printf("\n%-6s %-25s %10s %5s\n", "ID", "Title", "Price", "Qty");
 for (i = 0; i < n; i++)
 printf("%-6d %-25s %10.2f %5d\n", books[i].id, books[i].title, books[i].price, books[i].quantity);
}
float calculateTotalValue(struct Book *books, int n)
{
 float total = 0;
 int i;
 for (i = 0; i < n; i++)
 total += books[i].price * books[i].quantity;
 return total;
}
int findMostExpensive(struct Book *books, int n)
{
 int i, maxIndex = 0;
 for (i = 1; i < n; i++)
 if (books[i].price > books[maxIndex].price)
 maxIndex = i;
 return maxIndex;
}
float calculateMedianPrice(struct Book *books, int n)
{
 float *temp = (float *)malloc(n * sizeof(float));
 float median, t;
 int i, j;
 if (temp == NULL)
 {
 printf("Memory allocation failed for median calculation.\n");
 return 0;
 }
 for (i = 0; i < n; i++)
 temp[i] = books[i].price;
/* sort only the copy (bubble sort) */
 for (i = 0; i < n - 1; i++)
 for (j = 0; j < n - 1 - i; j++)
 if (temp[j] > temp[j + 1])
 {
 t = temp[j];
 temp[j] = temp[j + 1];
 temp[j + 1] = t;
 }
 if (n % 2 == 1)
 median = temp[n / 2];
 else
 median = (temp[n / 2 - 1] + temp[n / 2]) / 2;
 free(temp);
 return median;
}
float calculateReorderCost(struct Book *books, int n, int *reorderCount)
{
 float totalCost = 0, cost;
 int i, order;
 *reorderCount = 0;
 for (i = 0; i < n; i++)
 {
 if (books[i].quantity < 5)
 {
 order = 10 - books[i].quantity;
 cost = order * books[i].price * 0.8f;
 printf("%s - order %d copies - Rs. %.2f\n", books[i].title, order, cost);
 totalCost += cost;
 (*reorderCount)++;
 }
 }
 return totalCost;
}
int main()
{
 int n, idx, reorderCount;
 struct Book *books;
 float reorderCost;
 do
 {
 printf("Number of books: ");
 if (scanf("%d", &n) != 1)
 {
 int ch;
 while ((ch = getchar()) != '\n' && ch != EOF); /* clear bad input */
 n = 0;
 }
 if (n <= 0)
 printf("Invalid number. Please enter a value greater than 0.\n");
 } while (n <= 0);
 books = allocateBooks(n);
 if (books == NULL)
 {
 printf("Memory allocation failed. Exiting program.\n");
 return 1;
 }
 inputBooks(books, n);
 displayBooks(books, n);
 printf("\nTotal inventory value: Rs. %.2f\n", calculateTotalValue(books, n));
 idx = findMostExpensive(books, n);
 printf("Most expensive book: %s (Rs. %.2f)\n", books[idx].title, books[idx].price);
 printf("Median price: Rs. %.2f\n", calculateMedianPrice(books, n));
 printf("Reorder report (stock below 5, restock to 10 copies):\n");
 reorderCost = calculateReorderCost(books, n, &reorderCount);
 if (reorderCount == 0)
 printf("No books need to be reordered.\n");
 else
 {
 printf("Books to reorder: %d\n", reorderCount);
 printf("Total reorder cost: Rs. %.2f\n", reorderCost);
 }
 free(books);
 return 0;
}
