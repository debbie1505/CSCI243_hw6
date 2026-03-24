#include "String.h"
#include <stdlib.h>
#include <assert.h>

struct string_s {
    size_t cap;
    size_t len;
    unsigned char *content;
};

String str_create ( size_t capacity, size_t length, const unsigned char *data){
    String myString = NULL;

    myString = malloc(sizeof(struct string_s));

    assert( myString != NULL );

    if (capacity == 0) {
        myString->cap = 0;
        myString->len = 0;
    }

    if (capacity > 0) {
        if (capacity > length) 
            myString->cap = capacity;
        else 
            myString->cap = length;
    }

    if (length == 0 || data == NULL) {
        myString->content = '\0';
    }

    myString->len = length;
    
    myString->content = malloc(sizeof(capacity));
    for (size_t i = 0; i < myString->len; i++){
        myString->content[i] = data[i];
    }

   return myString;
}

void str_destroy ( String str){
    assert( str != NULL );

    if (str->content != NULL){
        free(str->content);
    }

    free(str);
}

char *str_to_c(const String str){
    char * data = NULL;
    data = malloc(sizeof(str->len + 1));

    assert( data != NULL );
    
    for (size_t i = 0; i < str->len + 1; i++){
        data[i] = str->content[i];
    }

    data[str->len] = '\0';
    return data;
}

size_t str_length( const String str){
    return str->len;
}

String str_reverse( const String str){
    // @pre
    assert( str != NULL);

    String reverse_str = NULL;
    reverse_str = malloc(sizeof(struct string_s));
    
    // @exception
    assert( reverse_str != NULL );

    reverse_str->cap = str->cap;
    reverse_str->len = str->len;

    int curr_last_i = str->len - 1;
    
    unsigned char *reverse_str_content = malloc(sizeof(str->cap));

    for ( size_t i = 0; i < str->len; i++){
        reverse_str_content[i] = str->content[curr_last_i];
        curr_last_i--;
    }

    reverse_str->content = reverse_str_content;

    return reverse_str;

}

size_t str_copy( String dst, const String src){
    assert (src != NULL);

    if (dst->cap < src->cap){
        dst->cap = src->cap;
    }
    size_t count_copy = 0;
    for (size_t i = 0; i < src->len; i++){
        dst->content[i] = src->content[i];
        count_copy++;
    }

    return count_copy;

}

size_t str_concat( String dst, const String src){
    assert ( src != NULL && dst != NULL );
    
    int start_index_dst = dst->len;
    int len_new_str = start_index_dst + src->len;
    int cap_new_str = len_new_str * 2;
    //reallocated/resize dst->content to fit the new string
    dst->content = realloc(dst->content, cap_new_str); 

    //update the new values of cap and len for the dst String
    dst->cap = cap_new_str;

    //initialize count_concat with the length of the original dst content
    // to confirm that we get the actual amount of char append to dst's content
    size_t count_concat = start_index_dst;

    size_t j = 0;
    for ( int i = start_index_dst; i < len_new_str; i++){
        if ( j < src->len ){
             dst->content[i] = src->content[j];
             count_concat++;
             j++;
        }
    }
    
    // dst->len is updated to whatever amount of char + the previous len of dst's content
    dst->len = count_concat;
    return count_concat;

}

int int_val_str(const String str){
    int int_val = 0;
    for ( size_t i = 0; i < str->len; i++){
        int_val += (int) str->content[i];
    }

    return int_val;
}


int str_compare (const String str1, const String str2){
    assert ( str1 != NULL && str2 != NULL);

    int int_val_str1 = int_val_str(str1);
    int int_val_str2 = int_val_str(str2);

    return int_val_str1 - int_val_str2;
}

int str_char_at( const String str, int index){
    assert( str != NULL );

    int i;
    if (index < 0){
        i = ( int )str->len + index;
    } else {
        i = index;
    }

    if (i < 0 || (size_t) i >= str->len) {
        return STR_ERROR;
    }

    return ( int )( unsigned char ) str->content[i];
}

String str_substring( const String str, int start, int end){
    String newString = NULL;
    newString = malloc(sizeof(struct string_s));

    assert ( str != NULL );

    newString->cap = str->cap;
    newString->len = end - start + 1;
    newString->content = NULL;
    newString->content = malloc(sizeof(newString->cap));
    

    int i = 0;
    while(start <= end) {
        newString->content[i] = str->content[start];
        start++;
        i++;
    }

    return newString;
}

        
