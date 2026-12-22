#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "CarEsp.h"
char Esc,Modo;
int Vit(char Tab[3][3]){  // função que verifica se houve vitória de algum jogador
	char Vencedor = '0'; // Variavel que vai armazenar 0, X ou O, se ninguem venceu, se o X venceu ou se o O venceu.
	int i,j,Vitoria = 0;
	for(i=0;i<3;i++){
		Vencedor = (Tab[i][0] == Tab[i][1] && Tab[i][1] == Tab[i][2])?Tab[i][0]:(Tab[0][i] == Tab[1][i] && Tab[1][i] == Tab[2][i])?Tab[0][i]: Vencedor; // Checa se houve vencedor nas colunas ou nas laterias
		
			
	}
	if(Tab[0][0]==Tab[1][1]&&Tab[1][1]==Tab[2][2]||Tab[0][2]==Tab[1][1]&&Tab[1][1]==Tab[2][0]){  // Verifica as duas vitorias das diagonais
		Vencedor = Tab[1][1];
	}
	Vitoria = (Vencedor=='O')?1:(Vencedor=='X')?2:Vitoria;	 // Se Vitoria for 1 o X venceu, se vitoria for 2, o X venceu. Se for 0, ninguem venceu.
	return(Vitoria);
}

void MostraTab(char Tab[3][3]){ // função que mostra o tabuleiro atual
	printf(" %c | %c | %c\n", Tab[0][0], Tab[0][1], Tab[0][2]);
	printf("---|---|---\n");
	printf(" %c | %c | %c\n", Tab[1][0], Tab[1][1], Tab[1][2]);
	printf("---|---|---\n");
	printf(" %c | %c | %c\n", Tab[2][0], Tab[2][1], Tab[2][2]);
}
int Escolha(char Tab[3][3]){ // Funcao que pega a escolha do usuario
	int Repete = 0;
	int Escolheu;
	while(1){
		int i,j;
		fflush(stdin);
		char EscolheuC = getche(); // Pega a escolha com gecthe so pra n precisar por enter e pra n poder ter dois digitos...
		Escolheu = EscolheuC - '0';
		if (Escolheu < 1 || Escolheu > 9) { // Se escolher um caractere que nao seja de 1 a 9
    	printf("\nOp%c%co inv%clida. Digite um n%cmero de 1 a 9.\n",ccdilha,atil,aagudo,uagudo);
    	continue;
	}
		i = (Escolheu-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
		j = (Escolheu-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
		if(Tab[i][j]=='O'||Tab[i][j]=='X'){ // Caso a escolha ja tenha sido escolhida
		printf("\nVoc%c selecionou uma posi%c%co j%c escolhida. Tente novamente.\n",ecircf,ccdilha,atil,aagudo);
		}
		else{
			return(Escolheu); // Foi selecionado uma posicao nao escolhida, entao retorna a escolha
		}
	}	
}

int TentaVencer(char Tab[3][3]){ // Funcao que a maquina verifica se da pra ela vencer o jogo. A funcao retorna 0 caso nao consiga vencer e retorna a escolha caso consiga
	int Escolha,i,j; // pra retornar qual escolha caso o computador encontre uma posicao que de pra vencer
	char TabBackup[3][3];
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			TabBackup[i][j] = Tab[i][j];
		}
	}
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			if(TabBackup[i][j]=='O'||TabBackup[i][j]=='X'){ // Se a posicao ja ta escolhida
				continue;
			}
			else{ // Se a posicao nao ta escolhida. TALVEZ fzr outra funcao aqui que so teste a vitoria pra n ter q desfazer a escolha depois... OU ENTAO DUPLICAR A MATRIZ PRA NAO SOBRECREVE-LA
				TabBackup[i][j] = 'X';   
				Escolha = (3*i)+j+1; // Escolha fica com o valor da casa que vai ser selecionada
				if(Vit(TabBackup)==2){					 
					return(Escolha);
				}
				else{
					TabBackup[i][j] = Tab[i][j]; // Desfaz a tentativa de esolha da maquina
				}
			}			
		}
	}
	return(0); // Caso nenhuma das opcoes tenha dado certo, o programa retorna 0
}

int TentaNPerder(char Tab[3][3]){ //Funcao que a maquina verifica se da pra ela impedir o outro de vencer
	int Escolha,i,j; // pra retornar qual escolha caso o computador encontre uma posicao que de pra vencer. TabBackup ele vai testar se vai ter uma vitoria com um backup pra n mudar a matriz original e evitar erros
	char TabBackup[3][3];
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			TabBackup[i][j] = Tab[i][j];
		}
	}
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			if(TabBackup[i][j]=='O'||TabBackup[i][j]=='X'){ // Se a posicao ja ta escolhida
				continue;
			}
			else{ // Se a posicao nao ta escolhida. TALVEZ fzr outra funcao aqui que so teste a vitoria pra n ter q desfazer a escolha depois... OU ENTAO DUPLICAR A MATRIZ PRA NAO SOBRECREVE-LA
				TabBackup[i][j] = 'O';
				Escolha = (3*i)+j+1; // Escolha fica com o valor da casa que vai ser selecionada
				if(Vit(TabBackup)==1){					
					return(Escolha);
				}
				else{
					TabBackup[i][j] = Tab[i][j]; // Desfaz a tentativa de esolha da maquina
				}
			}			
		}
	}
	return(0); // Caso nenhuma das opcoes tenha dado certo, o programa retorna 0
}
int ChecaCentro(char Tab[3][3]){ // Funcao que a maquina checa se da pra ela colocar no meio.	
	if(Tab[1][1]=='5'){
		return(1); // a posicao eh escolhivel
	}
	else{
		return(0); // a posicao nao eh escolhivel
	}
}

int CriaAtaqueDuplo(char Tab[3][3]){ // Funcao que a maquina checa se da pra ela criar um ataque duplo
	int i,j,k,l,m,n;
	char Duplicata[3][3], Triplicata[3][3]; //Matrizes que serao iguais a original pra testar se eh possivel realizar um duplo
	for(k=0;k<3;k++){
		for(l=0;l<3;l++){
			Duplicata[k][l] = Tab[k][l]; 			
			}
		}
	for(i=0;i<3;i++){
		for(j=0;j<3;j++){
			if(Tab[i][j]!='O'&&Tab[i][j]!='X'){								
				int Sair = 1; // Variavel que vai armazenar se foi criado um ataque duplo ou nao, se ela armazenar 0, o ataque duplo nao deu certo, se armazenar 1, deu certo
				
				Duplicata[i][j]='X'; // Insere uma escolha na duplicata pra ver se eh um ataque duplo (vera no proximo lance);
				for(k=0;k<3;k++){
					for(l=0;l<3;l++){																					
						if(Duplicata[k][l]!='O'&&Duplicata[k][l]!='X'){							
							Duplicata[k][l]='O'; // Insere uma possivel jogada do jogador
							if(TentaVencer(Duplicata)==0){ // Se a maquina tentou vencer apos a jogada do cara e nao conseguiu, entao nao foi um ataque duplo.
								Sair = 0;
								Duplicata[k][l]= 3*k+l+1+'0';
								break;								
							}
							Duplicata[k][l]= 3*k+l+1+'0';														
						}
						
						}
						if(Sair==0){
							break;
						}
						}
						if(Sair==1){
							return(3*i+j+1); // Se nao tiver dado 0 pra nenhuma das escolhas do jogador, eh porque foi um ataque duplo!
						}
						Duplicata[i][j] = 3*i+j+1+'0';
					}
				}
			}
			return(0); // Se nao tiver retornado antes, eh porque nao teve um ataque duplo.
		}
	

int ChecaDiagonais(char Tab[3][3], int dificuldade){ // Funcao que a maquina checa se da pra ela por nas diagonais. A dificuldade eh 1 pra modos dificeis e 0 pra modos faceis
	int DEscolhas[4] = {0,0,0,0}; // Vetor que armazena as possiveis escolhas da maquina (locais que estao vazios)
	int EscolhaDiagonal[4] = {0,0,0,0};
	int a=0;
	int Aleatorio; // numero pra gerar aleatoriedade
	int i,j;
	int QEPos = 0; // armazenara a quantidade de escolhas possiveis
	int EscolhasPessimas[4];
	if(Tab[0][0]!='X'&&Tab[0][0]!='O'){ // insere um dos espacos em branco no DEscolhas
		DEscolhas[a]=1;
		a++;
	}
	if(Tab[0][2]!='X'&&Tab[0][2]!='O'){ // insere um dos espacos em branco no DEscolhas
		DEscolhas[a]=3;
		a++;
	}
	if(Tab[2][0]!='X'&&Tab[2][0]!='O'){ // insere um dos espacos em branco no DEscolhas
		DEscolhas[a]=7;
		a++;
	}
	if(Tab[2][2]!='X'&&Tab[2][2]!='O'){ // insere um dos espacos em branco no DEscolhas
		DEscolhas[a]=9;
		a++;
	}
	if(dificuldade==1){
		ImpedeAtaqueDuplo(Tab,DEscolhas,EscolhasPessimas);       // Escolhas que se a maquina escolher, ela toma um ataque duplo
		for(i=0;i<4;i++){
			for(j=0;j<4;j++){
				if(DEscolhas[i]==EscolhasPessimas[j]){
					DEscolhas[i]=0;
				}
			}
		}	
	}
	
	for(i=0;i<4;i++){
		if(DEscolhas[i]!=0){
			EscolhaDiagonal[QEPos] = DEscolhas[i];
			QEPos++; // vai armazenar quantas opcoes vao ser possiveis
		}
	}
	if(!(QEPos)){ // Se nenhuma posicao for valida:
		return(0);
	}
	Aleatorio = rand() % QEPos;
	return(EscolhaDiagonal[Aleatorio]);
}


int ChecaLaterais(char Tab[3][3], int dificuldade){  // Funcao que a maquina checa se da pra ela por nas laterais. A dificuldade 1 eh pra modos dificeis e a dificuldade 0 eh pra modos faceis
	int LEscolhas[4] = {0,0,0,0}; // Vetor que armazena as possiveis escolhas da maquina (locais que estao vazios)
	int EscolhaLateral[4] = {0,0,0,0};
	int a=0;
	int Aleatorio; // numero pra gerar aleatoriedade	
	int QEPos = 0; // armazenara a quantidade de escolhas possiveis
	int i,j;
	int EscolhasPessimas[4];
	if(Tab[0][1]!='X'&&Tab[0][1]!='O'){ // insere uma dos espacos em branco no LEscolhas
		LEscolhas[a]=2;
		a++;
	}
	if(Tab[1][0]!='X'&&Tab[1][0]!='O'){ // insere uma dos espacos em branco no LEscolhas
		LEscolhas[a]=4;
		a++;
	}
	if(Tab[1][2]!='X'&&Tab[1][2]!='O'){ // insere uma dos espacos em branco no LEscolhas
		LEscolhas[a]=6;
		a++;
	}
	if(Tab[2][1]!='X'&&Tab[2][1]!='O'){ // insere uma dos espacos em branco no LEscolhas
		LEscolhas[a]=8;
		a++;
	}
	if(dificuldade == 1){ // caso esteja em um modo dificil
		ImpedeAtaqueDuplo(Tab,LEscolhas,EscolhasPessimas);       // Escolhas que se a maquina escolher, ela toma um ataque duplo
		for(i=0;i<4;i++){
			for(j=0;j<4;j++){
				if(LEscolhas[i]==EscolhasPessimas[j]){
					LEscolhas[i]=0;
				}
			}
		}
	}
	for(i=0;i<4;i++){
		if(LEscolhas[i]!=0){
			EscolhaLateral[QEPos] = LEscolhas[i];
			QEPos++;
		}
	}
	if(!(QEPos)){ // Se nenhuma posicao for valida:
		return(0);
	}
	Aleatorio = rand() % QEPos;
	return(EscolhaLateral[Aleatorio]);
}

int CriaEnfileirados(char Tab[3][3], int JogarSerio){ // Se JogarSerio for = 1, a maquina vai priorizar jogar nas diagonais. Se JogarSerio==0, a maquina vai ser menos inteligente e priorizar jogar nas laterais
	int a,b=0,i,j,l,c;
	int Possibilidades[8];
	if(JogarSerio==1){ // Se quiser priorizar as diagonais, vai ficar nessa ordem
		Possibilidades[0]=1;
		Possibilidades[1]=3;
		Possibilidades[2]=7;
		Possibilidades[3]=9;
		Possibilidades[4]=2;
		Possibilidades[5]=4;
		Possibilidades[6]=6;
		Possibilidades[7]=8;
	}
	else { // Se quiser priorizar as diagonais, vai ficar nessa ordem
		Possibilidades[0]=2;
		Possibilidades[1]=4;
		Possibilidades[2]=6;
		Possibilidades[3]=8;
		Possibilidades[4]=1;
		Possibilidades[5]=3;
		Possibilidades[6]=7;
		Possibilidades[7]=9;
	}
	int PossibilidadesEscolhiveis[8] = {0,0,0,0,0,0,0,0};
	int EscolhasPessimasL[4];
	int EscolhasPessimasD[4];
	int PossibilidadesReais[8];
	int PossibilidadesLateral[4] = {2,4,6,8};
	int PossibilidadesDiagonal[4] = {1,3,7,9};
	char Duplicata[3][3];
	for(a=0;a<8;a++){		
		for(i=0;i<3;i++){
			for(j=0;j<3;j++){
				Duplicata[i][j] = Tab[i][j];
				
			}
		}
		l = (Possibilidades[a]-1)/3;
		c =(Possibilidades[a]-1)%3;
		if(Possibilidades[a]!=(Duplicata[l][c]-'0')){
			continue;
		}
		Duplicata[l][c]= 'X';
		for(i=0;i<3;i++){
			int Pula=0; //Se der certo, Pula = 1 e vai pular os dois for
			for(j=0;j<3;j++){
				if(Duplicata[i][j]=='X'||Duplicata[i][j]=='O'){
					continue;
				}
				Duplicata[i][j] = 'X';
				if(Vit(Duplicata)==2){
					PossibilidadesEscolhiveis[b]=Possibilidades[a];
					b++;
					Pula=1;			
				}
				Duplicata[i][j] = (3*i)+j+1+'0';
				if(Pula==1){
					break;
				}
			}
			if(Pula==1){
				break;
			}
		} 
		
		
	}
	
	ImpedeAtaqueDuplo(Tab,PossibilidadesLateral,EscolhasPessimasL); // Armazena as possibilidades ruins das laterais
	ImpedeAtaqueDuplo(Tab,PossibilidadesDiagonal,EscolhasPessimasD); // Armazena as possibilidades ruins das diagonais
	for(i=0;i<4;i++){
		for(j=0;j<8;j++){
			if(EscolhasPessimasL[i]==PossibilidadesEscolhiveis[j]||EscolhasPessimasD[i]==PossibilidadesEscolhiveis[j]){
				PossibilidadesEscolhiveis[j]=0;
			}			
		}
	}
	for(i=0;i<8;i++){
		if(PossibilidadesEscolhiveis[i]!=0){
			return(PossibilidadesEscolhiveis[i]); // Vai retornar o primeiro que for possivel escolher
		}
	}
	return(0);	 // Se nenhuma possibilidade de pra fazer um ataque duplo, retorna 0			
}

int ImpedeAtaqueDuplo(char Tab[3][3], int Vet[4],int PossibilidadesErradas[4]){ // Funcao que a maquina checa se ela esta escolhendo um local em que tem ataque duplo
	int p=0,a,i,j,k,l,m,n;
	
	PossibilidadesErradas[0] = 0;	
	PossibilidadesErradas[1] = 0;	
	PossibilidadesErradas[2] = 0;	
	PossibilidadesErradas[3] = 0;
	for(a=0;a<4;a++){
		if(Vet[a]!=0){
			int GanhaNaProxima = 0; // Variavel ve se a posicao jogada vai dar pra vencer na proxima se o adversario nao impedir
			int Errato = 0; // Variavel que, se for encontrado uma posicao em que da um ataque duplo, ela sera 1 e sera dado break ate o proximo loop do for de a
			char Duplicata[3][3]; // Matriz que vai ter os mesmos valores da Tab soq vai inserir a possivel escolha, para nao mexer na matriz original...
			for(k=0;k<3;k++){
				for(l=0;l<3;l++){
					Duplicata[k][l] = Tab[k][l];
				}
			}
			i=(Vet[a]-1)/3;
			j=(Vet[a]-1)%3;
			Duplicata[i][j] = 'X'; // Testa jogar X em uma das posicoes do vetor
			GanhaNaProxima = TentaVencer(Duplicata); // Testa se a posicao jogada daria pra vencer na proxima rodada, caso de e nao de pro adversario impedir de ganhar e fazer o ataque duplo ao mesmo tempo, entao a jogada de tentar vencer tem prevalencia			
				char Triplicata[3][3]; // Matriz pra testar as possiveis escolhas do player apos a possivel escolha da maquina
				for(k=0;k<3;k++){ // For pra copiar a duplicata num backup Triplicata
					for(l=0;l<3;l++){
						Triplicata[k][l]=Duplicata[k][l];
					}
				}
				for(k=0;k<3;k++){
					for(l=0;l<3;l++){
						if(Triplicata[k][l]=='X'||Triplicata[k][l]=='O'){
							continue;
						}
						
						
							else{
							int PrimeiraEscolhaBola = (3*k)+l+1;
							if(GanhaNaProxima!=0&&GanhaNaProxima!=PrimeiraEscolhaBola){
								continue;
							}
							else{			
							Triplicata[k][l]='O'; // Insere uma possivel jogada do player pra ver se a maquina consegue se defender na proxima jogada de um ataque duplo
							
							int PossibilidadesDeDerrota = 0; // Variavel que tera quantas casas o adversario pode escolher na matriz triplicata pra ganhar. Se forem 2 ou mais, entao n tem como se defender
							int CasasDeDerrota[9] = {0,0,0,0,0,0,0,0,0}; // Variavel que armazena as casas que se o cara jogar ele ganha
														
							for(m=0;m<3;m++){
								for(n=0;n<3;n++){
									if(Triplicata[m][n]=='X'||Triplicata[m][n]=='O'){ // Se a casa ja esta escolhida
										continue;
									}
									else{
										Triplicata[m][n]='O';
										int EscolhaBola = (3*m)+n+1; // A possivel escolha do adversario
										if(Vit(Triplicata)==1){ //Se o kr ganhou escolhendo a casa
										PossibilidadesDeDerrota++;										
										}
										Triplicata[m][n] = EscolhaBola + '0'; // Desfaz a tentativa de esolha do adversario
									}
								}
							}
							if(PossibilidadesDeDerrota>1){ // Se nao eh possivel se defender, entao nao deve ser feita a escolha que foi tentada
								PossibilidadesErradas[p]=Vet[a]; // Entao esse teste foi uma das escolhas que foram erradas.
								p++;
								Errato = 1; // Teve um caso que se o kr escolhe uma posicao, e;e tem um ataque duplo...
							}
						}
						}
					if(Errato==1){
						break;
					}
					Triplicata[k][l] = '0' + (3*k)+l+1;
					}
				if(Errato == 1){
					break;
				}
				}
				
					
		}
	}
	return(0);
	 // Se nao tiver retornado antes, eh porque nao teve um ataque duplo.
}

void ModoPvp(){
	int i,j;
	char Mat[3][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'}};
	int Vez = 1; // Sempre q Vez for impar, o circulo vai estar jogando; sempre q Vez for par, o X vai estar jogando
	int Vitoria = 0;
	do{
	system("cls");
	printf("\nModo PvP.\n\n");
	MostraTab(Mat);
	if(Vez%2==0){
		printf("Digite o n%cmero da posi%c%co que o jogador do X ir%c marcar:\n",uagudo,ccdilha,atil,aagudo);
		}
	else{
		printf("Digite o n%cmero da posi%c%co que o jogador do c%crculo ir%c marcar:\n",uagudo,ccdilha,atil,iagudo,aagudo);
		}
	int EscNumero = Escolha(Mat); // Recebe a posicao em inteiro escolhida pelo jogador
	i = (EscNumero-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
	j = (EscNumero-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
	Mat[i][j] = (Vez%2==0)?'X':'O'; // se a variavael Vez for par, o X que jogou. Se Vez foi [impar, o O jogou. COLOCA A ESCOLHA NA MATRIZ		
	Vitoria = Vit(Mat);		
	Vez++;
	}while(Vitoria==0&&Vez<=9); // Vai continuar enquanto ninguem tiver vencido ou nao tiver terminado todas as casas ainda
	system("cls");
	printf("\nModo PvP.\n\n");
	MostraTab(Mat);
	if(Vitoria==1){
		printf("\nO jogador do c%crculo venceu.\n\n",iagudo);
	}
	else if(Vitoria==2){
		printf("\nO jogador do X venceu.\n\n");
	}
	else{
		printf("\nDeu velha. O jogo empatou!\n\n");
	}
	system("pause");
}









void ModoFacil(){
	int i,j,EscolhaMaquina; // Armazena qual escolha a maquina vai fazer
	char Mat[3][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'}};
	int Vez = 1; // Sempre q Vez for impar, o circulo vai estar jogando; sempre q Vez for par, o X vai estar jogando
	int Vitoria = 0;
	do{
	system("cls");
	printf("\nModo F%ccil.\n\n",aagudo);
	MostraTab(Mat);	
	if(Vez%2==1){ // Se eh vez do jogador
		printf("\nDigite o n%cmero da posi%c%co que voce quer marcar:\n",uagudo,ccdilha,atil);		
		int EscNumero = Escolha(Mat); // Recebe a posicao em inteiro escolhida pelo jogador
		i = (EscNumero-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
		j = (EscNumero-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
		Mat[i][j] = 'O'; // COLOCA A ESCOLHA NA MATRIZ		
		Vitoria = Vit(Mat);	// Verifica se houve vitoria do jogador
		}
	else{   // SE EH VEZ DA MAQUINA
		printf("\nA m%cquina vai jogar agora. Pressione qualquer tecla para continuar:\n",aagudo);
		getch();
		int EscolhaLateral[4]; // Vetor a ser preenchido com a escolha da lateral correta
		int EscolhaDiagonal[4];  // Vetor a ser preenchido com a escolha da lateral correta
		if(TentaNPerder(Mat)){
			EscolhaMaquina = TentaNPerder(Mat);
			i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
			j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
			Mat[i][j] = 'X';
			}	
		else if(TentaVencer(Mat)){
				EscolhaMaquina = TentaVencer(Mat);
				i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
				j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
				Mat[i][j] = 'X';
			}					
			else if(ChecaLaterais(Mat,0)){
					EscolhaMaquina = ChecaLaterais(Mat,0);
					i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
					j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
					Mat[i][j] = 'X';
					}
				else if(ChecaDiagonais(Mat,0)){
						EscolhaMaquina = ChecaDiagonais(Mat,0);
						i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
						j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
						Mat[i][j] = 'X';
							}
					else if(ChecaCentro(Mat)==1){
						Mat[1][1]='X';
							}	
							
		Vitoria = Vit(Mat);		
		}
		Vez++;		
	}while(Vitoria==0&&Vez<=9); // Vai continuar enquanto ninguem tiver vencido ou nao tiver terminado todas as casas ainda
	system("cls");
	printf("\nModo F%ccil.\n\n",aagudo);
	MostraTab(Mat);
	if(Vitoria==1){
		printf("\nVoc%c venceu o modo f%ccil! Parab%cns!\n\n",ecircf,aagudo,eagudo);
	}
	else if(Vitoria==2){
		printf("\nA m%cquina venceu. Game Over!\n\n",aagudo);
	}
	else{
		printf("\nDeu velha. O jogo empatou!\n\n");
	}
	system("pause");
	
	
}



void ModoMedio(){
	int i,j,EscolhaMaquina; // Armazena qual escolha a maquina vai fazer
	char Mat[3][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'}};
	int Vez = 1; // Sempre q Vez for impar, o circulo vai estar jogando; sempre q Vez for par, o X vai estar jogando
	int Vitoria = 0;
	do{
	system("cls");
	printf("\nModo M%cdio.\n\n",eagudo);
	MostraTab(Mat);	
	if(Vez%2==1){ // Se eh vez do jogador
		printf("\nDigite o n%cmero da posi%c%co que voc%c quer marcar:\n",uagudo,ccdilha,atil,ecircf);		
		int EscNumero = Escolha(Mat); // Recebe a posicao em inteiro escolhida pelo jogador
		i = (EscNumero-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
		j = (EscNumero-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
		Mat[i][j] = 'O'; // COLOCA A ESCOLHA NA MATRIZ		
		Vitoria = Vit(Mat);	// Verifica se houve vitoria do jogador
		}
	else{   // SE EH VEZ DA MAQUINA
		printf("\nA m%cquina vai jogar agora. Pressione qualquer tecla para continuar:\n",aagudo);
		getch();
		if(TentaVencer(Mat)){
			EscolhaMaquina = TentaVencer(Mat);
			i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
			j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
			Mat[i][j] = 'X';
		}
		else if(TentaNPerder(Mat)){
				EscolhaMaquina = TentaNPerder(Mat);
				i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
				j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
				Mat[i][j] = 'X';
				}
			else if(ChecaCentro(Mat)==1){
					Mat[1][1]='X';
					}				
					else if(ChecaLaterais(Mat,0)){
							EscolhaMaquina = ChecaLaterais(Mat,1);
							i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
							j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
							Mat[i][j] = 'X';
							}
						else if(ChecaDiagonais(Mat,0)){
								EscolhaMaquina = ChecaDiagonais(Mat,1);
								i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
								j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
								Mat[i][j] = 'X';
							}
							
		Vitoria = Vit(Mat);		
		}
		Vez++;		
	}while(Vitoria==0&&Vez<=9); // Vai continuar enquanto ninguem tiver vencido ou nao tiver terminado todas as casas ainda
	system("cls");
	printf("\nModo M%cdio.\n\n",eagudo);
	MostraTab(Mat);
	if(Vitoria==1){
		printf("\nVoc%c venceu o modo m%cdio! Parab%cns!\n\n",ecircf,eagudo,eagudo);
	}
	else if(Vitoria==2){
		printf("\nA m%cquina venceu. Game Over!\n\n",aagudo);
	}
	else{
		printf("\nDeu velha. O jogo empatou!\n\n");
	}
	system("pause");
	
}

void ModoDificil(){
	int i,j,EscolhaMaquina; // Armazena qual escolha a maquina vai fazer
	char Mat[3][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'}};
	int Vez = 1; // Sempre q Vez for impar, o circulo vai estar jogando; sempre q Vez for par, o X vai estar jogando
	int Vitoria = 0;
	do{
	system("cls");
	printf("\nModo Dif%ccil.\n\n",iagudo);
	MostraTab(Mat);	
	if(Vez%2==1){ // Se eh vez do jogador
		printf("\nDigite o n%cmero da posi%c%co que voc%c quer marcar:\n",uagudo,ccdilha,atil,ecircf);		
		int EscNumero = Escolha(Mat); // Recebe a posicao em inteiro escolhida pelo jogador
		i = (EscNumero-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
		j = (EscNumero-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
		Mat[i][j] = 'O'; // COLOCA A ESCOLHA NA MATRIZ		
		Vitoria = Vit(Mat);	// Verifica se houve vitoria do jogador
		}
	else{   // SE EH VEZ DA MAQUINA
		printf("\nA m%cquina vai jogar agora. Pressione qualquer tecla para continuar:\n",aagudo);
		getch();
		
		if(TentaVencer(Mat)!=0){
			EscolhaMaquina = TentaVencer(Mat);
			i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
			j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
			Mat[i][j] = 'X';
		}
		else if(TentaNPerder(Mat)){
				EscolhaMaquina = TentaNPerder(Mat);
				i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
				j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
				Mat[i][j] = 'X';
				}
			else if(ChecaCentro(Mat)==1){
					Mat[1][1]='X';
					}
				else if(CriaAtaqueDuplo(Mat)){
						int EscolhaDaMaquina = CriaAtaqueDuplo(Mat);
						i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
						j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
						Mat[i][j]='X';
					}
					else if(CriaEnfileirados(Mat,1)){
							EscolhaMaquina = CriaEnfileirados(Mat,1);
							i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
							j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
							Mat[i][j] = 'X';
							}
							else if(ChecaDiagonais(Mat,1)){
								EscolhaMaquina = ChecaDiagonais(Mat,1);
								i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
								j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
								Mat[i][j] = 'X';
							}
								else if(ChecaLaterais(Mat,1)){
									EscolhaMaquina = ChecaLaterais(Mat,1);
									i = (EscolhaMaquina-1)/3; // A linha vai ser o a razao entre o antecessor do numero escolhido e 3
									j = (EscolhaMaquina-1)%3; // A coluna vai ser o resto da divisao entre o antecessor do numero escolhido e 3
									Mat[i][j] = 'X';
								}		
		Vitoria = Vit(Mat);		
		}
		Vez++;		
	}while(Vitoria==0&&Vez<=9); // Vai continuar enquanto ninguem tiver vencido ou nao tiver terminado todas as casas ainda
	system("cls");
	printf("\nModo Dif%ccil.\n\n",iagudo);
	MostraTab(Mat);
	if(Vitoria==1){
		printf("\nVoc%c venceu! Parab%cns!\n\n",ecircf,eagudo);
	}
	else if(Vitoria==2){
		printf("\nA m%cquina venceu. Game Over!\n\n",aagudo);
	}
	else{
		printf("\nDeu velha. O jogo empatou!\n\n");
	}
	system("pause");
	
}






void main(){
	srand(time(NULL)); // gera a seed do jogo
	do{
		system("cls");
		printf("\nBem-vindo ao jogo da velha.\n\nPressione 1 para jogar Player vs Player;\nPressione 2 para contra o computador;\nPressione 3 para encerrar o programa.\n");
		fflush(stdin); // limpar um caractere q esteja voando
		Modo = getche();
		system("cls");
		switch(Modo){
			case '1':
				ModoPvp();	
				break;
			case '2':
				printf("\nPressione 1 para jogar o modo f%ccil;\nPressione 2 para jogar o modo m%cdio;\nPressione 3 para jogar o modo dif%ccil.\n",aagudo,eagudo,iagudo);
				int Dificuldade;
				Dificuldade = getche();
				system("cls");
				switch(Dificuldade){
					case '1':
						ModoFacil();
						break;
					case '2':
						ModoMedio();
						break;
					case '3':
						ModoDificil();
						break;	
				}
				break;
			case '3':
				printf("Obrigado por usar o programa!\n");	
				getch();			
				return;		
			default:
				printf("Voc%c n%co selecionou um valor v%clido (1, 2, 3, 4 ou 5)! Tente novamente!\n\n",ecircf,atil,aagudo);
				system("pause");
				break;
		}
	}
	while(Modo!=5);	
}

