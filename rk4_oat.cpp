#include <iostream>
#include <vector>
#include <fstream>


using namespace std;

struct Parametros
{
    double alfa = 1;// taxa de crescimento das presas
    double beta = 1;//taxa de descrecimento das presas
    double gamma = 1;//taxa de decrescimento dos predadores
    double delta = 1; //taxa de crescimento dos predadores
};

struct Condicoes_inicias
{
    double L0 = 2; //quantidade de presas inicialmente
    double A0 = 1; //quantidade de predadores inicialmente
};

struct Estado
{
    double L; //numero de presas
    double A; //numero de predadores
};

struct Valores_k
{
    Estado k1;
    Estado k2;
    Estado k3;
    Estado k4;
};


Estado derivadas(const Parametros &p, const Estado &v){
    Estado e;
    e.L = p.alfa*v.L - p.beta*v.L*v.A;
    e.A = p.delta*v.L*v.A -p.gamma*v.A;
    return e;
};

Estado temp(double x, const Estado &atual,const Estado &k){
    Estado t;
    t.L = atual.L + (x/2)*k.L;
    t.A = atual.A + (x/2)*k.A;
    return t;
};

vector<Estado> RK4 (const Condicoes_inicias &c, const Parametros &p, Valores_k &k, double h){
    Estado atual = {c.L0, c.A0};
    
    double tf = 20;
    vector <Estado> historico = {};
    historico.push_back(atual);
    


    


    for (double t0=0; t0<tf; t0+=h){
        k.k1 = (derivadas(p, atual));
        k.k2 = (derivadas(p, temp(h, atual, k.k1)));
        k.k3 = (derivadas(p, temp(h, atual, k.k2)));
        k.k4 = (derivadas(p, temp(2*h, atual, k.k3)));
            
        atual.L = atual.L + (h/6.0)*(k.k1.L+2*k.k2.L+2*k.k3.L+k.k4.L);
        atual.A = atual.A + (h/6.0)*(k.k1.A+2*k.k2.A+2*k.k3.A+k.k4.A);
        historico.push_back(atual);
    };
    return historico;
};

vector <Estado> OAT (const Condicoes_inicias &c, const Parametros &p, Valores_k &v, double h, const vector<Estado> &base, int j){
    Parametros p_mais, p_menos;
    Estado s_t;
    vector <Estado> sensibilidade;
    double pert = 0.1;
    double dp = 0;
    vector <double> p_result = {p.alfa, p.beta, p.gamma,p.delta};
    
    if(j==0){
        dp = pert*p.alfa;
        p_mais.alfa = p.alfa + dp;
        p_menos.alfa = p.alfa - dp;
        };
    if(j==1){
        dp = pert*p.beta;
        p_mais.beta = p.beta + dp;
        p_menos.beta = p.beta - dp;
        };
    if(j==2){
        dp = pert*p.gamma;
        p_mais.gamma = p.gamma + dp;
        p_menos.gamma = p.gamma - dp;
        };
    if(j==3){
        dp = pert*p.delta;
        p_mais.delta = p.delta + dp;
        p_menos.delta = p.delta - dp;
        };
    
    vector<Estado>resultado_mais = RK4(c, p_mais, v, h);
    vector<Estado>resultado_menos = RK4(c, p_menos, v, h);
    
    for (size_t t = 0; t < base.size(); t++)
    {
        s_t.L = (p_result[j]/base[t].L)*((resultado_mais[t].L - resultado_menos[t].L)/(2*dp)); 
        s_t.A = (p_result[j]/base[t].A)*((resultado_mais[t].A - resultado_menos[t].A)/(2*dp));

        sensibilidade.push_back(s_t);

    };
    return sensibilidade;
    };

    
    

int main(){
    Parametros p;
    Condicoes_inicias c;
    Valores_k v;
    double h = 0.2; //passo de tempo
    vector <Estado> base = RK4(c,p,v,h);
    vector<Estado> s_alfa = OAT(c, p, v, h, base, 0); 
    vector<Estado> s_beta = OAT(c, p, v, h, base, 1);
    vector<Estado> s_gamma = OAT(c, p, v, h, base, 2);
    vector<Estado> s_delta = OAT(c, p, v, h, base, 3);

    vector<Estado> analise_oat;

    ofstream arquivo("dados.csv");
    if(!arquivo.is_open()){
        cerr<< "Erro ao criar o arquivo";
    };

    arquivo<< "tempo,presa,predador\n";

    

    for(size_t i=0; i<base.size();i++){
        cout<<"Presa: "<<base[i].L<<"| Predador: "<<base[i].A<<"| Tempo: "<<i*h<<endl;
    
        arquivo << i*h << "," << base[i].L << "," << base[i].A <<"\n";
    };

    arquivo.close();
    
    ofstream arq_oat("sensibilidade.csv");
    if(!arq_oat.is_open()){
        cerr<< "Erro ao criar o arquivo";
    };

    arq_oat << "tempo,alfa_L,beta_L,gamma_L,delta_L,alfa_A,beta_A,gamma_A,delta_A\n";

    

    for(size_t i=0; i<base.size();i++){
        cout << "Tempo: " << i * h
         << " | Presa -> Alfa: " << s_alfa[i].L << ", Beta: " << s_beta[i].L
         << ", Gamma: " << s_gamma[i].L << ", Delta: " << s_delta[i].L
         << " || Predador -> Alfa: " << s_alfa[i].A << ", Beta: " << s_beta[i].A
         << ", Gamma: " << s_gamma[i].A << ", Delta: " << s_delta[i].A << "\n";

    arq_oat << i * h << ","
            << s_alfa[i].L << "," << s_beta[i].L << "," << s_gamma[i].L << "," << s_delta[i].L << ","
            << s_alfa[i].A << "," << s_beta[i].A << "," << s_gamma[i].A << "," << s_delta[i].A << "\n";
    };

    arq_oat.close();

    return 0;
};

