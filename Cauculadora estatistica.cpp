#include <vector>
#include <iostream>
#include <iomanip>
#include <Windows.h>
#include <algorithm>
#include <cstdlib>
#include <cmath>

using namespace std;

void linha(int tam=60){
    for(int i=0;i<tam;i++) cout << "-";
    cout << endl;
}

void titulo(string txt){
	system("cls");

	linha();
	cout << right;
	cout << "-"
	    << setw(35) << txt
	    << setw(24) << "-"
	    << endl;
	linha();
}

void cabecalhoResultado(){
	cout << "\n";
	linha();
	cout << "RESULTADOS\n";
	linha();
}

void pausar(){
	cout << "\n";
	linha();
	system("pause");
	system("cls");
}

struct classe{
    int li;
    int ls;
    int freq;
    float pMedio;
    };

void menu(){

	titulo("CALCULADORA ESTATISTICA");

	cout << "\n";
	cout << " [1] Dados nao agrupados\n";
	cout << " [2] Dados agrupados\n";
	cout << " [3] Dados agrupados em classes\n";
	cout << " [4] Sair\n";

	cout << "\n";
	linha();
}

int main(){
	system("color 0A");
    SetConsoleOutputCP(CP_UTF8);

	int op;
	int linhas;
	float soma = 0;
	int soma_frequencias = 0;
	float media;
	float mediana;
	int qtd_media_simples;
	float frequencia_acumulada = 0;

	while(true){
		menu();
		cout << "opcao : ";
		cin >> op;

		if(op == 4){
            break;
		}

		switch(op){

			case 1: {
				titulo("DADOS NAO AGRUPADOS");
				cout << "quantidade de valores : ";
				cin >> qtd_media_simples;

				vector<int> vetor(qtd_media_simples);
				mediana = 0;
				soma = 0;

				for(int i = 0; i < qtd_media_simples; i++){
					cout << "valor " << i + 1 << " : ";
					cin >> vetor[i];
					soma += vetor[i];
				}
				
				cout << left << "Lista de valores : |";
				
				for(int i = 0; i < qtd_media_simples; i++){
					if( i < qtd_media_simples - 1){
						cout << vetor[i] << "-";
					}
					if( i == qtd_media_simples - 1){
						cout << vetor[i] << "|" << endl;
					}
				}


				sort(vetor.begin(), vetor.end());

				media = (soma / qtd_media_simples);

				double somaQuadrados = 0;

				for(int i=0;i<qtd_media_simples;i++){
    				somaQuadrados += pow(vetor[i]-media,2);
				}

				double desvio = sqrt(somaQuadrados/qtd_media_simples);

				double cv = (desvio/media)*100;

				if(qtd_media_simples % 2 ==0){
					mediana = (vetor[qtd_media_simples / 2 - 1] + vetor[qtd_media_simples / 2]) / 2.0;
				}
				else {
					mediana = vetor[qtd_media_simples / 2];
				}


				cabecalhoResultado();

				cout<<fixed<<setprecision(2);

				cout << "Media   : " << media << endl;
				cout << "Mediana : " << mediana << endl;


				int maior_cont = 1;
				int cont = 1;

				for(int i = 0; i < qtd_media_simples - 1; i++){
				    if(vetor[i] == vetor[i+1]){
				        cont++;
				    } else {
				        if(cont > maior_cont){
				            maior_cont = cont;
				        }
				        cont = 1;
				    }
				}

				if(cont > maior_cont){
				    maior_cont = cont;
				}

				if(maior_cont == 1){
				    cout << "Moda: Amodal" << endl;
				}
				else{
				    cout << "Moda(s): ";

				    cont = 1;
				    int qtd_modas = 0;

				    for(int i = 0; i < qtd_media_simples - 1; i++){
				        if(vetor[i] == vetor[i+1]){
				            cont++;
				        } else {
				            if(cont == maior_cont){
				                cout << vetor[i] << " ";
				                qtd_modas++;
				            }
				            cont = 1;
				        }
				    }

				    if(cont == maior_cont){
				        cout << vetor[qtd_media_simples - 1] << " ";
				        qtd_modas++;
				    }

				    if(qtd_modas == 1){
                        cout << "(Unimodal)";
				    }
				    else if(qtd_modas == 2){
                        cout << "(Bimodal)";
				    }
				    else if(qtd_modas == 3){
                        cout << "(Trimodal)";
				    }
				    else{
                        cout << "(Multimodal)";
				    }
					
					cout << "/nDesvio padrao  : " << desvio << endl;
					cout << "Coef. variacao : " << cv << "%" << endl;
					
					if(cv < 15)
					   cout<<"Baixa dispersao\n";
					else if(cv <= 30)
					   cout<<"Media dispersao\n";
					else
					   cout<<"Alta dispersao\n";
					
				    cout << endl;
				}

				pausar();
				break;
			}

			case 2: {
				titulo("DADOS AGRUPADOS");
                linhas = 0;
				mediana = 0;
				soma = 0;
				soma_frequencias = 0;
				frequencia_acumulada = 0;

				cout << "quantidade de linhas : ";
				cin >> linhas;

				vector<vector<int>> matriz(linhas, vector<int>(2));

				cout << "Valores" << endl;

				for(int i = 0; i < linhas; i++){

					cout << "Valor " << i + 1 << " : ";
					cin >> matriz[i][0];
				}

				cout << "Frequecias" << endl;

				for(int i = 0; i < linhas; i++){

					cout << "Frequencia " << i + 1 << " : ";
					cin >> matriz[i][1];
				}

				linha();
				cout
				<< left
				<< setw(12)<<"Valor"
				<< setw(15)<<"Freq"
				<< setw(15)<<"Fac"<<endl;
				
				cout << right;
				
				linha();

				int fac = 0;

				for(int i = 0; i < linhas; i++){
    				fac += matriz[i][1];
					cout << left << setw(10) << matriz[i][0]
     				<< setw(15) << matriz[i][1]
     				<< fac << endl;
				}


				for(int i = 0; i < linhas; i++){

					soma += matriz[i][0] * matriz[i][1];

					soma_frequencias += matriz[i][1];
				}

				media = (soma / (float)soma_frequencias);

				double somaQuad = 0;

				for(int i=0;i<linhas;i++){
				    somaQuad += matriz[i][1] *
				                pow(matriz[i][0]-media,2);
				}
				
				double desvio = sqrt(somaQuad/soma_frequencias);
				
				double cv = (desvio/media)*100;

				int pos1, pos2;

				if(soma_frequencias % 2 == 0){
				    pos1 = soma_frequencias / 2;
				    pos2 = pos1 + 1;
				} else {
				    pos1 = pos2 = (soma_frequencias + 1) / 2;
				}

				int med1 = 0, med2 = 0;

				sort(matriz.begin(), matriz.end(),
				    [](const vector<int>& a, const vector<int>& b){
				        return a[0] < b[0];
				    }
				);

				for(int i = 0; i < linhas; i++){
				    frequencia_acumulada += matriz[i][1];

				    if(frequencia_acumulada >= pos1 && med1 == 0){
				        med1 = matriz[i][0];
				    }

				    if(frequencia_acumulada >= pos2){
				        med2 = matriz[i][0];
				        break;
				    }
				}


				if(soma_frequencias % 2 == 0){
				    mediana = (med1 + med2) / 2.0;
				}

				else{
				    mediana = med2;
				}

				cabecalhoResultado();

				cout<<fixed<<setprecision(2);
				
				cout << "Media   : " << media << endl;
				cout << "Mediana : " << mediana << endl;

				int maior_frequencia = 0;

				for(int i = 0; i < linhas; i++){
				    if(matriz[i][1] > maior_frequencia){
				        maior_frequencia = matriz[i][1];
				    }
				}

				bool amodal = true;
				for(int i = 0; i < linhas; i++){
				    if(matriz[i][1] != maior_frequencia){
				        amodal = false;
				        break;
				    }
				}

				if(amodal){
				    cout << "Moda: Amodal" << endl;
				}
				else{
				    cout << "Moda(s): ";

				    int qtd_modas = 0;

				    for(int i = 0; i < linhas; i++){
				        if(matriz[i][1] == maior_frequencia){
				            cout << matriz[i][0] << " ";
				            qtd_modas++;
				        }
				    }


				    if(qtd_modas == 1){
                        cout << "(Unimodal)" << endl;
				    }
				    else if(qtd_modas == 2){
				    cout << "(Bimodal)" << endl;
                    }
				    else if(qtd_modas == 3){
                        cout << "(Trimodal)" << endl;
                    }
				    else{
                        cout << "(Multimodal)" << endl;
                    }

					cout << "Desvio padrao  : " << desvio << endl;
					cout << "Coef. variacao : " << cv << "%" << endl;
					
					if(cv < 15)
					   cout<<"Baixa dispersao\n";
					else if(cv <= 30)
					   cout<<"Media dispersao\n";
					else
					   cout<<"Alta dispersao\n";
					
				    cout << endl;
				    
				    cout << "\nHISTOGRAMA\n";
					linha();
					
					int maior = 0;
					

					for(int i=0; i<linhas; i++){
						if(matriz[i][1] > maior){
							maior = matriz[i][1];
						}
					}
					
					for(int i=0; i<linhas; i++){
					

						int barras = (matriz[i][1] * 40) / maior;
					
						cout << setw(8) << matriz[i][0] << " | ";
					
						for(int j=0; j<barras; j++){
							cout << "█"; 
						}
					
						cout << " (" << matriz[i][1] << ")";
						cout << endl;
					}
					
					linha();
				}

				pausar();
				break;
			}

			case 3:{
				titulo("DADOS POR CLASSES");
				media = 0;
				linhas = 0;
				mediana = 0;
				soma = 0;
				soma_frequencias = 0;
				frequencia_acumulada = 0;
				int maior_frequencia = 0;

				cout << "quantidade de linhas : ";
				cin >> linhas;

				vector<classe> classes(linhas);

                for(int i = 0; i < linhas; i++){
                    cout << "Classe " << i + 1 << " : " << endl;
                    cout << "Limite inferior da classe : ";
                    cin >> classes[i].li;

                    cout << "Limite superior da classe : ";
                    cin >> classes[i].ls;
                    
                    classes[i].pMedio = (classes[i].li + classes[i].ls) / 2.0;
                }
                
                for(int i = 0; i < linhas; i++){
                	cout << "Frequencia  da classe " << i + 1 << " : ";
                    cin >> classes[i].freq;
				}
				
				linha();
				cout
				<< left
				<< setw(12)<<"Valor"
				<< setw(15)<<"Freq"
				<< setw(15)<<"Fac"
				<< setw(15)<<"Pmedio"<<endl;
				
				cout << right;
				
				linha();
				
				int fac = 0;
				
				for(int i = 0; i < linhas; i++){
					soma_frequencias += classes[i].freq;
    				fac += classes[i].freq;
					cout << classes[i].li << "-" << left << setw(10) << classes[i].ls << left << setw(15) 
					<< classes[i].freq << left << setw(16) << fac << classes[i].pMedio << endl;
				}
                
                
                for(int i = 0; i < linhas; i++){
                	soma += classes[i].pMedio * classes[i].freq;
				}               
                
                media = soma / soma_frequencias;
                	
  				double somaQuad = 0;

				for(int i=0;i<linhas;i++){
				    somaQuad += classes[i].freq *
				                pow(classes[i].pMedio-media,2);
				}
				
				double desvio = sqrt(somaQuad/soma_frequencias);
				
				double cv = (desvio/media)*100;
  					
				float posMediana = soma_frequencias / 2.0;
				int li_classe = 0;
				int ls_classe = 0;
				float freq_classe = 0;
				float fac_anterior = 0;
				float amplitude = 0;
				
				sort(classes.begin(), classes.end(),
				[](classe a, classe b){
   				return a.li < b.li;
				});
				
				for(int i = 0; i < linhas; i++){
					
					fac_anterior = frequencia_acumulada;
					
					frequencia_acumulada += classes[i].freq;
					
					if(frequencia_acumulada >= posMediana){
						li_classe = classes[i].li;
						ls_classe = classes[i].ls;
						freq_classe = classes[i].freq;
						amplitude = classes[i].ls - classes[i].li;
						break;
					}
				}
				
				mediana = li_classe + (((soma_frequencias / 2.0) - fac_anterior) / freq_classe) * amplitude;
				  
				cabecalhoResultado();

				cout<<fixed<<setprecision(2);
				
				cout << "Media   : " << media << endl;
				cout << "Mediana : " << mediana << " e esta na classe : |" << li_classe << "-" << ls_classe << "|" << endl; 
				  

				for(int i = 0; i < linhas; i++){
					if(classes[i].freq > maior_frequencia){
						maior_frequencia = classes[i].freq;
					}
				}

				bool amodal = true;
				for(int i = 0; i < linhas; i++){
				    if(classes[i].freq != maior_frequencia){
				        amodal = false;
				        break;
				    }
				}
				
				if(amodal){
					cout << "Moda: Amodal" << endl;
				}
				else{
				    cout << "Classe(s) modal(is): ";

				    int qtd_modas = 0;

				    for(int i = 0; i < linhas; i++){
				        if(classes[i].freq == maior_frequencia){
				            cout << "| " << classes[i].li << "  -  " << classes[i].ls << " |" << " ";
				            qtd_modas++;
				        }
				    }


				    if(qtd_modas == 1){
                        cout << "(Unimodal)" << endl;
				    }
				    else if(qtd_modas == 2){
				    cout << "(Bimodal)" << endl;
                    }
				    else if(qtd_modas == 3){
                        cout << "(Trimodal)" << endl;
                    }
				    else{
                        cout << "(Multimodal)" << endl;
                    }

					cout << "/nDesvio padrao  : " << desvio << endl;
					cout << "Coef. variacao : " << cv << "%" << endl;
					
					if(cv < 15)
					   cout<<"Baixa dispersao\n";
					else if(cv <= 30)
					   cout<<"Media dispersao\n";
					else
					   cout<<"Alta dispersao\n";
					
				    cout << endl;
				    
				    cout << "\nHISTOGRAMA\n";
				    
					int maior=0;
					
					for(int i=0;i<linhas;i++)
					 if(classes[i].freq > maior)
					   maior=classes[i].freq;
					
					for(int i=0;i<linhas;i++){
					
					    int barras=(classes[i].freq*40)/maior;
					
					    cout<<classes[i].li<<"-"<<classes[i].ls<<" | ";
					
					    for(int j=0;j<barras;j++)
					       cout<<"█";
					
					    cout<<" ("<<classes[i].freq<<")\n";
					}				    
				}				
					
				pausar();
				break;
			}
		}
	}
	return 0;
}