CODE CURRENTLY HIDDEN AS IT IS PART OF MY ASSIGNMENT, WILL MAKE PUBLIC AFTER IT HAS BEEN MARKED.

PageTurner Stock Checker is a C++ console program I built for my Programming Fundamentals module. It lets bookshop staff process customer orders for six titles.

The program asks for the customer's full name, then goes through each title one at a time and asks how many copies they want. Quantities have to be whole numbers from 0 to 20. If someone types letters or a number outside that range, the program clears the bad input and asks again rather than crashing or skipping ahead. Entering 0 skips that title.

For each title it compares the quantity wanted with the stock held and gives one of three statuses:

	•	Y: there's enough stock.
	•	P: there are some copies, but not enough.
	•	N: there are none left.

If the order can't be met, it offers a similar title instead, but only when that title has enough copies to cover the shortfall. If the customer says no, it offers whatever copies of the original title are left.

Stock goes down after every sale and stays updated between customers until the program closes. At the end of each order the program shows how many requests were met, the total cost and any titles it couldn't fully supply. Every order is also added to orders.txt, with prices to two decimal places. A do-while loop then asks whether to serve another customer.

The code is split into small functions:

	•	readWholeNumber and readYesNo validate input.
	•	statusFor works out the status.
	•	reportOrder handles supplying the order and the alternative title.
	•	titleFor, stockFor and priceFor look up each book's details.

Titles, stock and prices are kept in matching arrays. stockFor returns a reference, so a sale changes the real stock level.
