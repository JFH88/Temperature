#include <stdio.h>

struct data
{
	char name[1001];
	float temp;
	char metric;
	float dalamC;
};

void swap(struct data *a, struct data *b)
{
	struct data temp = *a;
	*a = *b;
	*b = temp;
}

int main()
{
	FILE *file = fopen("testdata.in", "r");
	
	struct data city[101];
	
	int i=0;
	while(!feof(file))
	{
		fscanf(file, "%[^#]#%f#%c ", city[i].name, &city[i].temp, &city[i].metric);
		i++;
	}
	int T = i;
	for(i=0;i<T;i++)
	{
		if(city[i].metric == 'C')
		{
			city[i].dalamC = city[i].temp;
		}
		else
		{
			city[i].dalamC = (city[i].temp-32) * (float)5/(float)9;
		}
	}
	int swapped;
	do{
		swapped = 0;
		for(i=0;i<T-1;i++)
		{
			if(city[i].dalamC>city[i+1].dalamC)
			{
				swap(&city[i], &city[i+1]);
				swapped = 1;
			}
		}
	}while(swapped == 1);
	
	do{
		swapped=0;
		for(i=0;i<T-1;i++)
		{
			if(city[i].name[0] > city[i+1].name[0] && city[i].dalamC == city[i+1].dalamC)
			{
				swap(&city[i], &city[i+1]);
				swapped = 1;
			}
			else if(city[i].name[0] == city[i+1].name[0] && city[i].name[1] > city[i+1].name[1] && city[i].dalamC == city[i+1].dalamC)
			{
				swap(&city[i], &city[i+1]);
				swapped = 1;
			}
		}
	}while(swapped==1);
	
	for(i=0;i<T;i++)
	{
		printf("%s is %.2f%c\n", city[i].name, city[i].temp, city[i].metric);
	}
	
	fclose(file);
	
	return 0;
}
