// layer.cpp		V.Rao, H.Rao
// compile for floating point hardware if available

#include "stdafx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <afx.h> 

#include <stdio.h>
#include <math.h>
#include <time.h>
#include "layer.h"
 

inline float squash(float input)
// squashing function
// use sigmoid -- can customize to something
// else if desired; can add a bias term too
//
{
	if (input < -50)
		return (float) 0.0;
	else if (input > 50)
		return (float) 1.0;
	else return (float)(1/(1+exp(-(double)input)));

}


inline float randomweight(unsigned init)
{
	int num;
	// random number generator
	// will return a floating point
	// value between -1 and 1

	if (init==1)	// seed the generator
		srand ((unsigned)time(NULL));

	num=rand() % 100;

	return 2*(float(num/100.00))-1;
}

inline float modifyweight( float &weight )
{
	int num=rand() % 100;
	return (float) (weight + 2.0*(float(num/1000.0))-1.0);
}

// the next function is needed for Turbo C++
// and Borland C++ to link in the appropriate
// functions for fscanf floating point formats:
static void force_fpf()
{
	float x, *y;
	y=&x;
	x=*y;
}

// -----------------------------------------
// 				layer                              
//------------------------------------------
IMPLEMENT_SERIAL( layer, CObject, 1 );
void layer::Serialize( CArchive &ar ) {
	CObject::Serialize( ar );
}


// -----------------------------------------
// 				input layer                              
//------------------------------------------
IMPLEMENT_SERIAL( input_layer, layer, 1 );
void input_layer::Serialize( CArchive &ar ) {
	layer::Serialize( ar );
}

void input_layer::Set( int i, int o) {
	num_inputs=i;
	num_outputs=o;

	outputs = new float[num_outputs];
	orig_outputs = new float[num_outputs];
	if ((outputs==0)||(orig_outputs==0)) {
		AfxMessageBox( "Not Enough Memmory for NeuralNets" );
		return;
	}          
		
	noise_factor= (float) 0.0;
}

input_layer::~input_layer()
{
	delete [] outputs;
	delete [] orig_outputs;
}
 

void input_layer::calc_out()
{
	//add noise to inputs                             
	// randomweight returns a random number
	// between -1 and 1

	int i;
	for (i=0; i<num_outputs; i++)
		outputs[i] =orig_outputs[i]*
			(1+noise_factor*randomweight(0));

}                    

void input_layer::set_NF(float noise_fact)
{
	noise_factor=noise_fact;
}



// -----------------------------------------
// 				output layer                              
//------------------------------------------ 

void output_layer::Set( int ins, int outs)
{
	int i, j, k;
	num_inputs=ins;
	num_outputs=outs;
	weights = new float[num_inputs*num_outputs];
	output_errors = NULL;
	back_errors = new float[num_inputs];
	outputs = new float[num_outputs];
	expected_values = new float[num_outputs];
	cum_deltas = new float[num_inputs*num_outputs];
	past_deltas = new float[num_inputs*num_outputs];

	if ((weights==0)||(back_errors==0)
		||(outputs==0)||(expected_values==0)
		||(past_deltas==0)||(cum_deltas==0)) {
		AfxMessageBox( "Not Enough Memmory for NeuralNets" );
		return;
	}

	// zero cum_deltas and past_deltas matrix
	for (i=0; i< num_inputs; i++)
		{
		k=i*num_outputs;
		for (j=0; j< num_outputs; j++)
			{
			cum_deltas[k+j] = (float) 0.0;
			past_deltas[k+j] = (float) 0.0;
			}
		}
}

output_layer::~output_layer()
{
	delete [] weights;
	delete [] expected_values;
	delete [] back_errors;
	delete [] outputs;
	delete [] past_deltas;
	delete [] cum_deltas;
}


void output_layer::calc_out()
{                            

	int i,j,k;        
	float accumulator= (float) 0.0;


	for (j=0; j<num_outputs; j++) {
		
		for (i=0; i<num_inputs; i++) {     
			k=i*num_outputs;
			if (weights[k+j]*weights[k+j] > 1000000.0) {
				weights[k+j] = (float) 1000.0;
				//char msg[80];
				//sprintf(msg, "NNet weight blowing up. Weight in(%d) out(%d) is %f.", i, j, weights[k+j]);
				//AfxMessageBox( CString(msg) + CString("\nTry a smaller learning constant, e.g. beta=0.02.") );
				//return;
			}
			outputs[j]=weights[k+j]*(*(inputs+i));
			accumulator+=outputs[j];
		}
		// use the sigmoid squash function
		outputs[j]=squash(accumulator);
		accumulator = (float) 0.0;
	}

}            



void output_layer::calc_error(float & error)
{        
int i, j, k;                      
	float accumulator=(float) 0.0;
	float total_error=(float) 0.0;
    
	for (j=0; j<num_outputs; j++) {
		output_errors[j] = expected_values[j]-outputs[j];
		total_error+=output_errors[j];
	}

	error=total_error;

	for (i=0; i<num_inputs; i++) {
		k=i*num_outputs;
		for (j=0; j<num_outputs; j++) {
			back_errors[i]=	weights[k+j]*output_errors[j];
			accumulator+=back_errors[i];
		}
		back_errors[i]=accumulator;
		accumulator= (float) 0.0;
		// now multiply by derivative of
		// sigmoid squashing function, which is
		// just the input*(1-input)
		back_errors[i]*=(*(inputs+i))*(1-(*(inputs+i)));
	}
}	

void output_layer::randomize_weights()
{
	int i, j, k;
	const unsigned first_time=1;

	const unsigned not_first_time=0;
	float discard;

	discard=randomweight(first_time);

	for (i=0; i< num_inputs; i++) {
		k=i*num_outputs;
		for (j=0; j< num_outputs; j++)
			weights[k+j]=randomweight(not_first_time);
	}	
}

void output_layer::modify_weights()
{
	int i, j, k;

	const unsigned not_first_time=0;
	for (i=0; i< num_inputs; i++) {
		k=i*num_outputs;
		for (j=0; j< num_outputs; j++)
			weights[k+j]=modifyweight(weights[k+j]);
	}	
}

void output_layer::update_weights(const float beta, 
					const float alpha)
{
	int i, j, k;
	float delta;

	// learning law: weight_change =
	//		beta*output_error*input + alpha*past_delta

	for (i=0; i< num_inputs; i++) {
		k=i*num_outputs;
		for (j=0; j< num_outputs; j++) {
			delta=beta*output_errors[j]*(*(inputs+i))
				+alpha*past_deltas[k+j];
			weights[k+j] += delta;
			cum_deltas[k+j]+=delta; // current cycle
		}
	}
}

void output_layer::update_momentum()
{
	// This function is called when a 
	// new cycle begins; the past_deltas
	// pointer is swapped with the
	// cum_deltas pointer. Then the contents
	// pointed to by the cum_deltas pointer
	// is zeroed out.
	int i, j, k;
	float * temp;

	// swap
	temp = past_deltas;
	past_deltas=cum_deltas;
	cum_deltas=temp;

	// zero cum_deltas matrix
	// for new cycle
	for (i=0; i< num_inputs; i++) {
		k=i*num_outputs;
		for (j=0; j< num_outputs; j++)
			cum_deltas[k+j]= (float) 0.0;
	}
}

void output_layer::list_weights()
{
	int i, j, k;

	for (i=0; i< num_inputs; i++) {
		k=i*num_outputs;
		for (j=0; j< num_outputs; j++) {
			char msg[80];
			sprintf( msg, "weight[%d, %d] is %f", i, j, weights[k+j]);
			AfxMessageBox( msg );
		}
	}
			
}

void output_layer::list_errors()
{
	int i, j;

	for (i=0; i< num_inputs; i++) {
		char msg[80];
		sprintf( msg, "backerror[%d] is %f", i, back_errors[i] );
		AfxMessageBox( msg );
	}
			
	for (j=0; j< num_outputs; j++) {
		char msg[80];
		sprintf( msg, "outputerrors[%d] is %f", j, output_errors[j] );
		AfxMessageBox( msg );
	}
				
}

IMPLEMENT_SERIAL( output_layer, layer, 1 );
void output_layer::Serialize( CArchive &ar ) {
	ar.SerializeClass(RUNTIME_CLASS(layer));
	layer::Serialize( ar );

	if ( ar.IsStoring() ) {
		for (int i=0; i< num_inputs; i++) {
			int k=i*num_outputs;
			for (int j=0; j< num_outputs; j++) {
				ar << weights[k+j];
			}
		}
	} else {
		for (int i=0; i< num_inputs; i++) {
			int k=i*num_outputs;
			for (int j=0; j< num_outputs; j++) {
				ar >> weights[k+j];
			}
		}
	}
    
}

void output_layer::list_outputs()
{
	int j;

	for (j=0; j< num_outputs; j++) {
		char msg[80];
		sprintf( msg, "outputs[%d] is %f", j, outputs[j] );
		AfxMessageBox( msg );
	}
}
    

// -----------------------------------------
// 				middle layer                              
//------------------------------------------
 
 
middle_layer::~middle_layer()
{
	/*
	delete [] weights;
	delete [] output_errors;
	delete [] back_errors;
	delete [] outputs;
	*/

}

IMPLEMENT_SERIAL( middle_layer, output_layer, 1 );

void middle_layer::Serialize( CArchive &ar ) {
	ar.SerializeClass(RUNTIME_CLASS(output_layer));
	output_layer::Serialize( ar );
}


void middle_layer::calc_error()
{        
	int i, j, k;                      
	float accumulator=(float)0.0;
          
	for (i=0; i<num_inputs; i++)
		{
		k=i*num_outputs;
		for (j=0; j<num_outputs; j++)
			{                     
			back_errors[i]=
				weights[k+j]*(*(output_errors+j));
			accumulator+=back_errors[i];
			}                          
		back_errors[i]=accumulator;
		accumulator=(float)0.0;
		// now multiply by derivative of
		// sigmoid squashing function, which is
		// just the input*(1-input)
		back_errors[i]*=(*(inputs+i))*(1-(*(inputs+i)));
		}

}	


// -----------------------------------------
// 				network layer                              
//------------------------------------------
 
network::network(CString filename)
{
	position=0L;
}

network::~network()
{
	// clear out final layer's output_layer first
	output_layer *pOL = (output_layer *) layer_ptr[number_of_layers-1];
	delete [] pOL->output_errors;

	for (int i=0; i<number_of_layers; i++) delete layer_ptr[i];

	delete [] buffer;
}

void network::set_training(const unsigned & value)
{
	training=value;
}

unsigned network::get_training_value()
{
	return training;
}


void network::set_up_network()
{
	int i,j,k;
	//-------------------------------------------------------	
	// Construct the layers							
	//
	//-------------------------------------------------------	 



	layer_ptr[0] = new input_layer();
	layer_ptr[0]->Set(0,layer_size[0]);

	for (i=0;i<(number_of_layers-2);i++) {
		layer_ptr[i+1] = new middle_layer();
		layer_ptr[i+1]->Set(layer_size[i],layer_size[i+1]);
	}

	layer_ptr[number_of_layers-1] = new output_layer();
	layer_ptr[number_of_layers-1]->Set(layer_size[number_of_layers-2],layer_size[number_of_layers-1]);

	for (i=0;i<(number_of_layers-1);i++)
		{
		if (layer_ptr[i] == 0)
			{
			AfxMessageBox( "Not Enough Memmory for NeuralNets" );
			return;
			}
		}

	//-------------------------------------------------------	
	// Connect the layers
	//
	//-------------------------------------------------------	 
	// set inputs to previous layer outputs for all layers,
	//	except the input layer

	for (i=1; i< number_of_layers; i++)
		layer_ptr[i]->inputs = layer_ptr[i-1]->outputs;


		
	// for back_propagation, set output_errors to next layer
	//		back_errors for all layers except the output
	//		layer and input layer  
	output_layer *pOL = (output_layer *) layer_ptr[number_of_layers-1];
	pOL->output_errors = new float[ pOL->num_outputs ];

	for (i=1; i< number_of_layers -1; i++)
		((output_layer *)layer_ptr[i])->output_errors = 
			((output_layer *)layer_ptr[i+1])->back_errors;

	// define the IObuffer that caches data from
	// the datafile
	i=layer_ptr[0]->num_outputs;// inputs
	j=layer_ptr[number_of_layers-1]->num_outputs; //outputs
	k=MAX_VECTORS;

	buffer=new float[(i+j)*k];
	if (buffer==0) {
		AfxMessageBox( "Not Enough Memmory for NeuralNets" );
		return;
	}

}


void network::randomize_weights()
{ 
	int i;

	for (i=1; i<number_of_layers; i++)
		((output_layer *)layer_ptr[i])->randomize_weights();
}

void network::modify_weights()
{ 
	int i;

	for (i=1; i<number_of_layers; i++)
		((output_layer *)layer_ptr[i])->modify_weights();
}


void network::update_weights(const float beta, const float alpha)
{
	int i;

	for (i=1; i<number_of_layers; i++)
		((output_layer *)layer_ptr[i])->update_weights(beta,alpha);
}

void network::update_momentum()
{
	int i;

	for (i=1; i<number_of_layers; i++)
		((output_layer *)layer_ptr[i])->update_momentum();
}


IMPLEMENT_SERIAL( network, CObject, 1 );

void network::Serialize(CArchive& ar) {
	CObject::Serialize( ar );

	if ( ar.IsStoring() ) {
		for (int i=1; i<number_of_layers; i++) 
			layer_ptr[i]->Serialize( ar ) ;
	} else {
		for (int i=1; i<number_of_layers; i++) 
			layer_ptr[i]->Serialize( ar ) ;
	}
}

void network::list_weights()
{
	int i;

	for (i=1; i<number_of_layers; i++) {
		char msg[80];
		sprintf(msg, "layer number : %d", i );
		AfxMessageBox( msg );
		((output_layer *)layer_ptr[i])->list_weights();          
	}
}

int network::ReadLayers( CString filename ) {
	CFile f;
	if (!f.Open( filename, CFile::modeRead ) ) {
		#ifdef _DEBUG
			afxDump << "Unable to open file " << filename << "\n";
		#endif
		// generate some weights on our own
		return 0;
	}

	CArchive ar( &f, CArchive::load );

	this->Serialize( ar );

	ar.Close();
	f.Close();
	return 1;
}

void network::WriteLayers( CString filename ) {
	CFile f;
	if (!f.Open( filename, CFile::modeCreate | CFile::modeWrite ) ) {
		#ifdef _DEBUG
			afxDump << "Unable to open file " << filename << "\n";
			return;
		#endif
	}

	CArchive ar( &f, CArchive::store );

	this->Serialize( ar );

	ar.Close();
	f.Close();
}

void network::list_outputs()
{
	int i;

	for (i=1; i<number_of_layers; i++) {
		char msg[80];
		sprintf(msg, "layer number : %d", i );
		AfxMessageBox( msg );
		((output_layer *)layer_ptr[i])->list_outputs();          
	}
}
                                
void network::list_errors()
{
	int i;

	for (i=1; i<number_of_layers; i++) {
		char msg[80];
		sprintf(msg, "layer number : %d", i );
		AfxMessageBox( msg );
		((output_layer *)layer_ptr[i])->list_errors();          
		}
}



void network::set_up_pattern(int buffer_index)
{
	// read one vector into the network
	int i, k;
	int ins, outs;

	ins=layer_ptr[0]->num_outputs;
	outs=layer_ptr[number_of_layers-1]->num_outputs;
	if (training==1)
		k=buffer_index*(ins+outs);
	else 
		k=buffer_index*ins;

	for (i=0; i<ins; i++)
		((input_layer*)layer_ptr[0])
				->orig_outputs[i]=buffer[k+i];

	if (training==1)
	{
		for (i=0; i<outs; i++)

			((output_layer *)layer_ptr[number_of_layers-1])->
				expected_values[i]=buffer[k+i+ins];
	}	

}		
 
 
 
void network::forward_prop()
{
	int i;
	for (i=0; i<number_of_layers; i++)
		{
		layer_ptr[i]->calc_out(); //polymorphic
					// function
		}
}

void network::backward_prop(float & toterror)
{
	int i;

	// error for the output layer
	((output_layer*)layer_ptr[number_of_layers-1])->
				calc_error(toterror);
		
	// error for the middle layer(s)
	for (i=number_of_layers-2; i>0; i--)
		{
		((middle_layer*)layer_ptr[i])->
				calc_error();

		}
		
} 

void network::set_NF(float noise_fact)
{
	((input_layer*)layer_ptr[0])->set_NF(noise_fact);
}


SinglePlayerAttack::SinglePlayerAttack() {
	number_of_layers = 3;
	layer_size[0] = 13;
	layer_size[1] = 39;
	layer_size[2] = 1;
	set_up_network();
	// generate random weights
	randomize_weights();
	set_NF( (float) 0.0 );

	pInputLayer = (input_layer *) layer_ptr[0];
	pOutputLayer = (output_layer *) layer_ptr[number_of_layers-1];
	szFileName = CString("NNAttack.dat");
};

void SinglePlayerAttack::Set() {
	if (!ReadLayers( szFileName )) {
		AfxMessageBox(CString("Error reading") + szFileName );
	}

};

DefenseSpell::DefenseSpell() {
	number_of_layers = 3;
	layer_size[0] = 8;
	layer_size[1] = 24;
	layer_size[2] = 1;
	set_up_network();
	szFileName = CString("NNDefense.dat");
	// generate random weights
	randomize_weights();
	set_NF( (float) 0.0 );

	pInputLayer = (input_layer *) layer_ptr[0];
	pOutputLayer = (output_layer *) layer_ptr[number_of_layers-1];
	szFileName = CString("NNDefense.dat");
};

void DefenseSpell::Set() {
	if (!ReadLayers( szFileName )) {
		AfxMessageBox(CString("Error reading") + szFileName );
	}

};

Evade::Evade() {
	number_of_layers = 3;
	layer_size[0] = 4;
	layer_size[1] = 15;
	layer_size[2] = 1;
	set_up_network();
	szFileName = CString("NNEvade.dat");
	// generate random weights
	randomize_weights();
	set_NF( (float) 0.0 );

	pInputLayer = (input_layer *) layer_ptr[0];
	pOutputLayer = (output_layer *) layer_ptr[number_of_layers-1];
	szFileName = CString("NNEvade.dat");
};

void Evade::Set() {
	if (!ReadLayers( szFileName )) {
		AfxMessageBox(CString("Error reading") + szFileName );
	}

};

