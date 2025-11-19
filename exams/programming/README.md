## CSCI 114 Programming Exam Fall 2025

For this exam you will be using the following data set:

https://www.kaggle.com/datasets/mexwell/bug-attraction

Feel free to spend a few minutes looking at the Kaggle page, there are some helpful descriptions of the data and how it was collected.

The data was collected in an effort to understand how different lights attracted different insects. Each row gives the types (biological order) and numbers of bugs collected in a single trap. The traps were fitted with a particular type of light, there were 5 different light types and some traps had no light. Various other pieces of data were recorded as well, including the phase of the moon.

Your task will be to create 3 different outputs, two graphs and one table from the data. Read through the full description so that you can think about the different variables and data structures you will need in your program.

The .csv included in the Github repo has been cleaned and does not have any data errors.

#### Task 1: Data table

For this task make a table that shows for each order which light type is the most attractive. To make this calculation straightforward you do not need to consider any other factor besides ranking for each order the total number per light type.

Print out this table to the terminal formatted as nicely as possible.

#### Task 2: Scatter Plot

For this task we are interested in creating a scatter plot using the moon phase. You will make two plots: one for the urban "BG" site and one for the "LK" and "Stunt" sites. Choose appropriate variables and data structures to create a scatter plot of the total number of bugs for each row vs. the "Standardized Moon" for that row. Thus each row becomes a data point in scatter plot. The moon phase should be the x-axis, the number of bugs the y-value. Make one scatter plot for the "BG" site and one scatter plot for the "LK" and "Stunt" sites combined. Z-score normalize the total number of bugs per row for each plot before plotting.

Also on each plot, draw the linear regression line for this data and add the line equation and R^2 value for the linear regression.

Make sure to include appropriate x and y labels on the graph.

#### Task 3: Bar Chart

For this task first find the 4 most common insect orders overall. Then create a stacked bar chart (the 5th example on the "bar-plot" page), where there is a bar for each light type. The components of each bar are the count for each of the 4 most common orders for that particular light type. Said another way, each bar will have four components representing the counts for the 4 most common orders. Make sure to include appropriate group labels and a legend.

Think about how you can do this problem programmatically, i.e without hard-coding the 4 most common insect orders.

For this task the matplotplusplus documentation on bar plots will be helpful:

https://alandefreitas.github.io/matplotplusplus/plot-types/discrete-data/bar-plot/

Here is code that generates a stacked bar plot with three groups and 4 values per group:

```c++
#include <cmath>
#include <matplot/matplot.h>
#include <random>

int main() {
	using namespace matplot;

	std::vector<std::vector<double>> Y = {
		{2, 2, 2}, {2, 5, 8}, {3, 6, 9}, {8, 10, 12}, {8, 10, 12}};
	barstacked(Y);

	show();
	return 0;
}
```

This generates this graph:

![image-20251117144333090](/Users/goodney/src/csci114/fall2025/exams/programming/assets/image-20251117144333090.png)

You will need to generate 6 groups (one for each light type: A, B, C, LED, CFL, No), and each group will have 4 sections given by the counts from the 4 most common orders overall. Make sure to add appropriate labels and a legend.