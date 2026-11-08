typedef enum e_strat // memorise le flag choisi
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}	t_strat;

typedef struct s_stack // regroupe une stack en un seul obj
{
	int	*data;
	int	size;
}	t_stack;

typedef struct s_ctx
{
	t_stack		a;           // stack A avec une capacite de n
	t_stack		b;           // stack B avec une capacite de n
	int			n;           // le nombre total d'element au depart.
	float		disorder;    // calculer une seule fois apres le parsing
	t_strategy	strat;       // flag donner par le user
	const char	*complexity; // type de complexite utilisee
	int			bench;       // un bool pour savoir si on affiche les metrique sur stderr
	int			count[11];   // compteur par ope indexer par enum t_op
	t_op		*ops;        // tab des opes generer
	int			ops_len;     // tab des opes generer
}	t_ctx;
