#include "String.h"
#include <stdlib.h>
#include <assert.h>

struct string_s {
    size_t cap;
    size_t len;
    unsigned char *content;
};

String str_create ( size_t capacity, size_t length, const unsigned char *data){
    String myString = malloc(sizeof(struct string_s));
    
    // assert space is allocated for myString
    assert( myString != NULL );
    
    //Conditions for what cap will be
    myString->cap = (capacity > length ) ? capacity : length;
    
    //Condition for what length will be
    if (data == NULL || length == 0 ) {
        myString->len = 0;
    } else {
        myString->len = length;
    }

    myString->content = malloc(myString->cap + 1);

    if (length > 0) {
         for (size_t i = 0; i < myString->len; i++){
             myString->content[i] = data[i];
         }
     }

     myString->content[myString->len] = '\0';

     return myString;
}

void str_destroy ( String str){
    assert( str != NULL );

    if (str->content != NULL){
        free(str->content);
    }

    free(str);
    str = NULL;
}

char *str_to_c(const String str){
    char * data = NULL;
    data = malloc(str->cap + 1);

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
    if (str->content == NULL){
        return NULL;
    }
    
    String reverse_str = str_create(str->cap, str->len, NULL);
    for ( size_t i = 0; i < str->len; i++){
        reverse_str->content[i] = str->content[str->len - 1 - i];
    }
    reverse_str->content[str->len] = '\0';
    reverse_str->len = str->len;
    
    return reverse_str;

}

size_t str_copy( String dst, const String src){
    assert (src != NULL);
    
    if ( dst == src ) return dst->len;

    unsigned char *new_content = realloc(dst->content, src->cap + 1);
    if(new_content == NULL) {
        return 0;
    }
    
    dst->content = new_content;
    if (dst->cap < src->len){
        dst->cap = src->cap;
    }
    dst->content = new_content;
    size_t count_copy = 0;
    
    if ( src->len > 0){
        for (size_t i = 0; i < src->len; i++){
            dst->content[i] = src->content[i];
            count_copy++;
        }
    }
    
    dst->len = src->len;
    dst->content[dst->len] = '\0';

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
    assert ( str != NULL );
 
    if (start < 0){
        start += (int)str->len;
    }
    if (end < 0) {
        end += (int)str->len;
    }
    
    size_t new_len = end - start + 1;
    String newString = str_create(str->cap, new_len, NULL);
    
    for ( size_t i = 0; i < new_len; i++){
        newString->content[i] = str->content[start + i];
    }
    newString->len = new_len;
    newString->content[new_len] = '\0';
    return newString;
}

        
