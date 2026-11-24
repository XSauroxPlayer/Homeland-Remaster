// layer.h		V.Rao, H. Rao
// header file for the layer class heirarchy and
// the network class
                                
#define MAX_LAYERS	5
#define MAX_VECTORS	100


class network;
class SinglePlayerAttack;
class SinglePlayerAttackInfo;
class DefenseSpell;
class DefenseSpellInfo;
class Evade;
class EvadeInfo;
class Kohonen_network;

class layer : public CObject
{
	DECLARE_SERIAL( layer )
protected:
	int num_inputs;
	int num_outputs;
	float *outputs;	// pointer to array of outputs
	float *inputs; 	// pointer to array of inputs, which are outputs of some other layer

	friend network;
	friend Kohonen_network; // update for Kohonen model
	friend SinglePlayerAttack;
	friend SinglePlayerAttackInfo;
	friend DefenseSpell;
	friend DefenseSpellInfo;
	friend Evade;
	friend EvadeInfo;
public:
	layer() { num_inputs = num_outputs = 0; }
	virtual ~layer() {}
	virtual void Set( int, int ) {};
	virtual void calc_out() {};
	virtual void Serialize( CArchive &ar );
};

	

class input_layer: public layer
{
	DECLARE_SERIAL( input_layer )
private:
	float noise_factor;
	float * orig_outputs;
	friend SinglePlayerAttack;
	friend SinglePlayerAttackInfo;
	friend DefenseSpell;
	friend DefenseSpellInfo;
	friend Evade;
	friend EvadeInfo;
public:
	input_layer() {}
	virtual ~input_layer();
	virtual void Set( int, int );
	virtual void calc_out();
	void set_NF(float);
	virtual void Serialize( CArchive &ar );
	
	friend network;	
};

class middle_layer;

class output_layer:	public layer
{
	DECLARE_SERIAL( output_layer )
protected:
	float * weights;
	float * output_errors; // array of errors at output
	float * back_errors; // array of errors back-propagated
	float * expected_values;	// to inputs
	float * cum_deltas;	// for momentum
	float * past_deltas;	// for momentum

	friend SinglePlayerAttack;
	friend SinglePlayerAttackInfo;
	friend DefenseSpell;
	friend DefenseSpellInfo;
	friend Evade;
	friend EvadeInfo;

    friend network;
public:
	output_layer() {}
	virtual ~output_layer();    
	virtual void Set( int, int );
	virtual void calc_out();
	void calc_error(float &);
	void randomize_weights();
	void update_weights(const float, const float);
	void modify_weights();
	void update_momentum();
	void list_weights();
	void list_errors();
	void list_outputs();
   	virtual void Serialize( CArchive &ar );
};


class middle_layer:	public output_layer
{
	DECLARE_SERIAL( middle_layer )
public:
	middle_layer() {};
    virtual ~middle_layer();
	void calc_error();
	virtual void Serialize( CArchive &ar );
};	


class network : public CObject
{
	DECLARE_SERIAL( network )
public:
	layer *layer_ptr[MAX_LAYERS];
    int number_of_layers;
    int layer_size[MAX_LAYERS];
    float *buffer;
    fpos_t position;
    unsigned training;
	CString szFileName;
public:
    network( CString filename="" );
    virtual ~network();
	void set_training(const unsigned &);
	unsigned get_training_value();
	void set_up_network();
	void randomize_weights();
	void modify_weights();
	void update_weights(const float, const float);
	void update_momentum();
	void list_weights();
	int ReadLayers( CString filename );
	void WriteLayers( CString filename );
	void write_outputs(FILE *);
	void list_outputs();
	void list_errors();
	void forward_prop();
	void backward_prop(float &);
	int fill_IObuffer(FILE *);
	void set_up_pattern(int);
	void set_NF(float);
	virtual void Serialize(CArchive& ar);
};	    
    
class SinglePlayerAttack : public network {
public:
	input_layer *pInputLayer;
	output_layer *pOutputLayer;
	SinglePlayerAttack();
	void Set();
	virtual ~SinglePlayerAttack();
};

class DefenseSpell : public network {
public:
	input_layer *pInputLayer;
	output_layer *pOutputLayer;
	DefenseSpell();
	void Set();
	virtual ~DefenseSpell();
};

class Evade : public network {
public:
	input_layer *pInputLayer;
	output_layer *pOutputLayer;
	Evade();
	void Set();
	virtual ~Evade();
};
