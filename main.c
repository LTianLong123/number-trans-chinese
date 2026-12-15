#include <stdio.h>
#include <unistd.h>

// Chinese number total
#define ZH_NUMS_LEN 10

// print help message
static void print_usage(const char *prog)
{
	printf("Usage: %s [-hs]", prog);
	printf("\n");
	printf("Options:\n");
	printf("  -h    show help information\n");
	printf("  -s    simple mode(only print result)\n");
}

// not show input prompt message when use '-s'
static void opt_s_print_input_prompt(int opt_s)
{
	if (opt_s != 1)
	{
		printf("[Number range: from 0 to 9999]\n");
		printf("Input number(int): ");
	}
}

// not show output prompt message when use '-s'
static void opt_s_print_output_prompt(int opt_s)
{
	if (opt_s != 1)
	{
		printf("Chinese number: ");
	}
}

int main(int argc, char *argv[])
{
	// init Options
	int opt_s = 0;

	// init number
	int number			= 0;
	int number_first	= 0;
	int number_tenth	= 0;
	int number_hundred	= 0;
	int number_thousand = 0;

	// init chinese numbers string
	char *zh_nums[ZH_NUMS_LEN] = {
		"零",
		"一",
		"二",
		"三",
		"四",
		"五",
		"六",
		"七",
		"八",
		"九",
	};
	char *zh_num_first	  = "";
	char *zh_num_tenth	  = "";
	char *zh_num_hundred  = "";
	char *zh_num_thousand = "";

	// init chinese number place string
	char *zh_nums_places[] = {
		"十",
		"百",
		"千",
	};
	char *zh_place_tenth	= "";
	char *zh_place_hundred	= "";
	char *zh_place_thousand = "";

	// Options setting
	for (int i = 1; i < argc; i++)
	{
		const char *arg = argv[i];
		if (arg[0] != '-' || arg[1] == '\0' || arg[2] != '\0')
		{
			fprintf(stderr, "Useless option: %s\n", arg);
			fprintf(stderr, "Use '%s -h' to learn how to use\n", argv[0]);
			return 1;
		}
		switch (arg[1])
		{
			case 's':
				opt_s = 1;
				break;
			case 'h':
				print_usage(argv[0]);
				return 0;
			default:
				fprintf(stderr, "Useless option: %s\n", arg);
				fprintf(stderr, "Use '%s -h' to learn how to use\n", argv[0]);
				return 1;
		}
	}

	// input number
	opt_s_print_input_prompt(opt_s);
	scanf("%d", &number);

	// way to get numbers, chinese numbers, and chinese number place
	number_thousand	  = number / 1000;
	number_hundred	  = number % 1000 / 100;
	number_tenth	  = number % 100 / 10;
	number_first	  = number % 10;
	zh_num_thousand	  = zh_nums[number_thousand];
	zh_num_hundred	  = zh_nums[number_hundred];
	zh_num_tenth	  = zh_nums[number_tenth];
	zh_num_first	  = zh_nums[number_first];
	zh_place_thousand = zh_nums_places[2];
	zh_place_hundred  = zh_nums_places[1];
	zh_place_tenth	  = zh_nums_places[0];

	// print number and chinese char
	if (number >= 0)
	{
		if (number < 10)
		{
			opt_s_print_output_prompt(opt_s);
			printf("%s\n", zh_num_first);
		} else if (number < 100)
		{
			if (number_tenth == 1)
			{
				zh_num_tenth = "";
			}
			if (number_first == 0)
			{
				zh_num_first = "";
			}
			opt_s_print_output_prompt(opt_s);
			printf("%s%s%s\n", zh_num_tenth, zh_place_tenth, zh_num_first);
		} else if (number < 1000)
		{
			if (number_tenth == 0 && number_first == 0)
			{
				zh_num_tenth   = "";
				zh_place_tenth = "";
			}
			if (number_tenth == 0 && number_first != 0)
			{
				zh_place_tenth = "";
			}
			if (number_first == 0)
			{
				zh_num_first = "";
			}
			opt_s_print_output_prompt(opt_s);
			printf("%s%s%s%s%s\n",
				   zh_num_hundred, zh_place_hundred, zh_num_tenth, zh_place_tenth, zh_num_first);
		} else if (number < 10000)
		{
			if (number_hundred == 0 && number_tenth == 0 && number_first == 0)
			{
				// 1 - 0 - 0 - 0
				zh_num_tenth	 = "";
				zh_num_hundred	 = "";
				zh_place_tenth	 = "";
				zh_place_hundred = "";
				zh_num_first	 = "";
			}
			if (number_hundred == 0 && number_tenth == 0 && number_first != 0)
			{
				// 1 - 0 - 0 - x
				zh_num_hundred	 = "";
				zh_place_tenth	 = "";
				zh_place_hundred = "";
			}
			if (number_hundred == 0 && number_tenth != 0 && number_first == 0)
			{
				// 1 - 0 - x - 0
				zh_place_hundred = "";
				zh_num_first	 = "";
			}
			if (number_hundred == 0 && number_tenth != 0 && number_first != 0)
			{
				// 1 - 0 - x - x
				zh_place_hundred = "";
			}
			if (number_hundred != 0 && number_tenth == 0 && number_first == 0)
			{
				// 1 - x - 0 - 0
				zh_num_tenth   = "";
				zh_place_tenth = "";
				zh_num_first   = "";
			}
			if (number_hundred != 0 && number_tenth == 0 && number_first != 0)
			{
				// 1 - x - 0 - x
				zh_place_tenth = "";
			}
			if (number_hundred != 0 && number_tenth != 0 && number_first == 0)
			{
				// 1 - x - x - 0
				zh_num_first = "";
			}
			opt_s_print_output_prompt(opt_s);
			printf("%s%s%s%s%s%s%s\n",
				   zh_num_thousand, zh_place_thousand,
				   zh_num_hundred, zh_place_hundred,
				   zh_num_tenth, zh_place_tenth, zh_num_first);
		}
	} else
	{
		printf("Error! Number out of range.\n");
	}

	return 0;
}
