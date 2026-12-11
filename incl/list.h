
#ifndef DI_LIST_H
#define DI_LIST_H

	#define container_of(ptr, type, member) \
    	((type *)((char *)(ptr) - offsetof(type, member)))

	typedef struct intrusive_list_s {
		// doubly intrusive linked list
		struct intrusive_list_s *next;
		struct intrusive_list_s *prev; 
	} intrusive_list_t;

	typedef struct intrusive_tree_s {
		// intrusive tree linked list
		struct intrusive_tree_s *left;
		struct intrusive_tree_s *right;
		struct intrusive_tree_s *parent;
	} intrusive_tree_t;

	
	
#endif
