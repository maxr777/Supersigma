#ifndef DATABASE_SCHEMA_H
#define DATABASE_SCHEMA_H

enum Status {
    Active,
    Suspended,
    Archived,
};

enum ParentType {
    ParentNone,
    ParentBook,
    ParentExtract,
    ParentCard,
};

typedef struct {
    int id;
    char *name;
} Concept;

typedef struct {
    int id;
    int parent_id;
    int parent_type;
    int status;
    int concept_id;
    unsigned long long priority;
    char *front;
    char *back;
    char *reference;
    unsigned long long created_time;
    unsigned long long next_review;
} Card;

typedef struct {
    int id;
    int card_id;
    unsigned long long review_time;
} CardHistory;

typedef struct {
    int id;
    int parent_id;
    int parent_type;
    int status;
    int concept_id;
    unsigned long long priority;
    char *front;
    char *reference;
    unsigned long long created_time;
    unsigned long long next_review;
} Extract;

typedef struct {
    int id;
    int extract_id;
    unsigned long long review_time;
} ExtractHistory;

typedef struct {
    int id;
    int status;
    int concept_id;
    unsigned long long priority;
    char *address;
    unsigned long long created_time;
    unsigned long long next_review;
} Book;

typedef struct {
    int id;
    int book_id;
    unsigned long long review_time;
} BookHistory;

#endif
