#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

/*
 * struct to store movie informatioin
 * each movie will be dynamically allocated and stored in linked list node
*/

struct movie{
    char *title;
    int year;

    int lang_count;
    char **languages;   //dynamic array of language syrings 
                    
    double rating; 
};

/*
 * linked list node 
 * each node points to one movie and the next node in the list
*/ 
struct node{ 
    struct movie *data; 
    struct node *next;
};

/*--function prototypes--*/

// loads csv file, builds the linked list, returns # of movies loaded 
int load_movies(const char *filename, struct node **head);

// menu function
void print_menu(void);
void show_by_year(struct node *head);
void highest_each_year(struct node *head);
void option_language(struct node *head);

// linked list and memory helpers
struct movie *create_movie(const char *title, int year, char **languages, 
                            int lang_count, double rating);
void append_node(struct node **head, struct movie *m);
void free_movie(struct movie *m);
void free_list(struct node *head);

// parsing helpers 
char** parse_languages(const char *field, int *lang_count);
void free_temp_languages(char **langs, int count);


// -- main -- //
int main(int argc, char *argv[])
{
    if (argc < 2){
        printf("Pass csv file as argument\n");
        return 1;
    }

    struct node *head = NULL;
    int count = load_movies(argv[1], &head);
    printf("processed file %s and parsed data for %d movies\n",
                argv[1], count);

    int choice = 0;
    while (choice != 4){
        print_menu();
        printf("\nEnter a choice 1-4: ");
        scanf("%d", &choice);

        if (choice == 1) show_by_year(head);
        else if (choice == 2) highest_each_year(head);
        else if (choice == 3) option_language(head);
        else if (choice == 4) break;
        else printf("Invalid choice, try again\n");
    }

    free_list(head); 
    return 0;
}
/* 
 * movie creation 
 * allocates and fills movie struct 
 * makes deep copies of all string/lang entries
*/

struct movie *create_movie(const char *title, int year, char **languages, 
                            int lang_count, double rating)
{
    // allocate movie struct 
    struct movie *m = malloc(sizeof(struct movie));
    if(m == NULL)
        return NULL;

    // store simple values 
    m->title = strdup(title);
    m->year = year;
    m->lang_count = lang_count;
    m->rating = rating; 

    // allocate array of language pointers
    m-> languages = malloc(sizeof(char*) * lang_count);
    // copy each language string
    for (int i = 0; i < lang_count; i++){
        m->languages[i] = strdup(languages[i]);
    }

    return m;
}

// linked list helpers 

// append movie node to end of list 
void append_node(struct node **head, struct movie *m)
{
    struct node *new_node = malloc(sizeof(struct node));

    new_node->data = m;
    new_node->next = NULL;

    if(*head == NULL){
        *head = new_node;
        return;
    }

    struct node *current = *head; 
    while (current->next != NULL){
        current = current->next;
    }
    current->next = new_node;
}

// filter by year 
void show_by_year(struct node *head)
{
    int target_year;
    int found = 0;
    printf("Enter the year for which you want to see movies: ");
    scanf("%d", &target_year);

    struct node *current = head;
    while (current){
        if (current->data->year == target_year){
            printf("%s\n", current->data->title);
            found = 1;
        }
        current = current -> next; 
    }

    if(!found)
        printf("No data about movies released in the year %d\n", 
                    target_year);
}

// find highest rated by year 
void highest_each_year(struct node *head)
{
    int start_year = 1900;
    int end_year = 2021; 
    int range = end_year - start_year + 1; //122 optiosn

    // allocate array of movie pointers and set to NULL
    struct movie **best_movies = calloc(range, sizeof(struct movie*));

    struct node *current = head;
    while (current != NULL){
        struct movie *m = current->data; 
        int index = m->year - start_year;
                                 
        // if year is in range -> 
        if(index >= 0 && index < range){
            // havent found matching option yet or other rated higher
            if(best_movies[index] == NULL || m->rating >
                    best_movies[index]->rating){
                best_movies[index] = m;
            }
        }
        current = current->next; 
    }

    // print winner
    for(int i = 0; i < range; i++){
        if(best_movies[i] != NULL){
            printf("%d %.1f %s\n", 
                    best_movies[i]->year,
                    best_movies[i]->rating,
                    best_movies[i]->title);
        }
    }

    free(best_movies); // free temp array 

}

void option_language(struct node *head){
    char target[21];

    printf("Enter the language: ");
    scanf("%s", target);
    struct node *current = head;
    while(current){
        for(int i = 0; i < current->data->lang_count; i++){
            if(strcmp(current->data->languages[i], target) == 0){
                printf("%d %s\n", current->data->year, 
                        current->data->title);
                break;
            }
        }
        current = current ->next; 
    }
}

// frees one movie and internal dynamic memory 
void free_movie(struct movie *m)
{
    // free title 
    free(m->title);

    // free language string 
    for(int i = 0; i < m->lang_count; i++){
        free(m->languages[i]);
    }

    // free language array 
    free(m->languages);

    // free movie struct
    free(m);
}
// frees languages 
void free_temp_languages(char **languages, int count){
    for(int i =0; i < count; i++)
        free(languages[i]);
    free(languages);
}

// frees linked list and all movies inside it
void free_list(struct node *head)
{
    struct node *current = head;

    while (current != NULL){
        struct node *next_node = current->next; 


        free_movie(current->data);
        free(current); 

        current = next_node; 
    }
}

// menu 
void print_menu(void)
{
    printf("\n1. Show movies released in a specific year\n");
    printf("\n2. Show highest rated movie for each year\n");
    printf("\n3. Show the title/year for all movies in specific lang\n"); 
    printf("\n4. Exit\n");
}

/* 
 * parse languages 
 * returns dynamically allocated char** and sets lang_count
 * must free memory after
*/
char** parse_languages(const char *field, int *lang_count)
{
    char *copy = strdup(field);
    char *ptr = copy;

    // remove brackets 
    if (ptr[0] == '[') ptr++;
    int len = strlen(ptr);
    if (len > 0 && ptr[len-1] == ']') ptr[len-1] = '\0';

    // count lang by counting semicolons 
    int count = 1; 
    for(int i = 0; ptr[i] != '\0'; i++){
        if (ptr[i] == ';') count++;
    }
    *lang_count = count; 

    // malloc the array 
    char **result = malloc(sizeof(char*) * count);

    // fill array 
    char *saveptr; 
    char *token = strtok_r(ptr, ";", &saveptr);
    int i = 0;
    
    while (token != NULL){
        result[i] = strdup(token);
        i++;
        token = strtok_r(NULL, ";", &saveptr);

    }

    free(copy);
    return result;
}

/* 
 * load movies 
 * opens csv file, parses each line, creates movie structs,
 * appends them to linked list, returns # of movies loaded 
*/ 

int load_movies(const char *filename, struct node **head)
{
    FILE *fp = fopen(filename, "r");
    if(fp==NULL){
        perror("error opening file");
        return 0;
    }

    char *line = NULL;
    size_t len = 0;
    int count = 0;

    getline(&line, &len, fp); //skip header 
                              //
    while(getline(&line, &len, fp) != -1){
        // removing newline
        int slen = strlen(line);
        if (slen > 0 && (line[slen-1] == '\n' || line[slen-1] == '\r'))
            line[slen-1] = '\0';
        if (slen > 1 && line[slen-2] == '\r') line[slen-2] = '\0';

        // tokenie by comma? 
        char *saveptr = NULL;
        char *title = strtok_r(line, ",", &saveptr);
        char *year_str = strtok_r(NULL, ",", &saveptr);
        char *lang_str = strtok_r(NULL, ",", &saveptr);
        char *rating_str = strtok_r(NULL, ",", &saveptr);

        int lang_count = 0;
        char **languages = parse_languages(lang_str, &lang_count);

        // deep copy into movie stuct 
        struct movie *m = create_movie(title, atoi(year_str), languages,
                        lang_count, atof(rating_str));
        append_node(head, m);

        // free temp parse result 
        free_temp_languages(languages, lang_count);
        count++;
    }

    free(line);
    fclose(fp);
    return count;
}
