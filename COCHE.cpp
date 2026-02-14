#include <iostream>
#include <random>

using namespace std;

#include <chrono>

std::mt19937& rng() {
    static std::mt19937 gen(
        static_cast<unsigned>(
            std::chrono::high_resolution_clock::now()
                .time_since_epoch().count()
        )
    );
    return gen;
}

int Generador0a10() {
    static std::mt19937 gen(
        static_cast<unsigned>(
            std::chrono::high_resolution_clock::now()
                .time_since_epoch().count()
        )
    );
    static std::uniform_int_distribution<int> dist(0, 10);
    return dist(gen);
}



class Coche{
private:
   int vida;
   int ataque;
   int velocidad;
   bool es_mayor = false;
public:
   
   Coche(){
      vida=0;
      ataque=0;
      velocidad=0;
   }
      
   void SetCoef(int a, int b,int c){
      vida = a;
      ataque = b;
      velocidad = c;
   }
   
   void SetVida(int a){
      vida = a;
   }
    
   int GetVida(){
      if(vida < 0)
         vida = 0;
      return vida;
   }
   
   int GetAtaque(){
      return ataque;
   }
   
   int GetVelocidad(){
      return velocidad;
   }
   
   
   void GenTotal(){
      do{
         vida = std::uniform_int_distribution<int>(1, 5)(rng());
         ataque = std::uniform_int_distribution<int>(1, 5)(rng());
         velocidad = 12 - vida - ataque;
      }while(velocidad < 1 || velocidad > 5);
   }
   
   void Mensaje(){
      cout << "Pulse A para atacar, E para ataque especial(30 % de certeza) y R para rendirse:";
   }
   
   void Decision(Coche& coche){
      Mensaje();
      char letra;
      cin >> letra;
      while(letra != 'A' && letra != 'E' && letra != 'R'){
         cout << "Pulse la letra correcta:";
         cin >> letra;
         cout << "\n";
      }
      if(letra == 'A')
         Ataque(coche);
      else if(letra == 'E')
         Especial(coche);
      else if(letra == 'R')
         Rendirse();
      
   }
   
   void Rendirse(){
      cout << "Has perdido la batalla";
      cout << "\n";
      SetVida(0);
   }
   
   bool ComprobarVelocidad(Coche& coche1){
      return GetVelocidad() >= coche1.GetVelocidad();
   }
   
   void Ataque(Coche& coche1){
      int atck = GetAtaque();
      int vida2;
      vida2 = coche1.GetVida()-atck;
      coche1.SetVida(vida2);
   }
   
   void Especial(Coche& coche){
      int num;
      int atck = 2 * GetAtaque();
      int vida2;
      num = Generador0a10();
      if(num >= 0 && num <= 3){
         vida2 = coche.GetVida()-atck;
         coche.SetVida(vida2);
         cout << "Hubo suerte";
         cout << "\n";
      }
      else{
         Suerte();
         cout << "\n";
      }
   }
      
   void Suerte(){
      cout << "No hubo suerte";
      cout << "\n";
   }
   
   void AtaqueAutomatico(Coche& objetivo) {
      int num = Generador0a10();
      if(num <= 7) {
         cout << "El coche enemigo ataca y reduce " << GetAtaque() << " de vida.\n";
         Ataque(objetivo);
      } else {
         cout << "El coche enemigo intenta un ataque especial.\n";
         Especial(objetivo);
      }
   }
   
   void Turno(Coche& enemigo) {
      if(ComprobarVelocidad(enemigo)) {
         Decision(enemigo);
         if(enemigo.GetVida() > 0)
            enemigo.AtaqueAutomatico(*this);
      }else{
         enemigo.AtaqueAutomatico(*this);
         if(GetVida() > 0)
            Decision(enemigo);
      }
   }


      
};

int main(){
   Coche coche1;
   Coche coche2;
   int turno = 1;
   
   cout << "Bienvenido al juego";
   cout << "\n";
   cout << "///////////////////";
   cout << "\n";
   cout << "\n";
   
   cout << "El primer coche tiene las siguientes características:";
   cout << "\n";
   coche1.GenTotal();
   cout << "\n";
   cout << "Vida: " << coche1.GetVida() << "\n";
   cout << "Ataque: " << coche1.GetAtaque() << "\n";
   cout << "Velocidad: " << coche1.GetVelocidad() << "\n";
   cout << "\n";
   
   cout << "El segundo coche tiene las siguientes características:";
   cout << "\n";
   coche2.GenTotal();
   cout << "\n";
   cout << "Vida: " << coche2.GetVida() << "\n";
   cout << "Ataque: " << coche2.GetAtaque() << "\n";
   cout << "Velocidad: " << coche2.GetVelocidad() << "\n";
   cout << "\n";
   
   cout << "\n";
   if(coche1.ComprobarVelocidad(coche2))
      cout << "El primer coche tendrá preferencia";
   else
      cout << "El segundo coche tendrá preferencia";
   cout << "\n";
   cout << "\n";
   
   
   while(coche1.GetVida() > 0 && coche2.GetVida() > 0){
      cout << "Turno: " << turno;
      cout << "\n";
      cout << "\n";
      coche1.Turno(coche2);
   
      cout << "El primer coche tiene las siguientes características:";
      cout << "\n";
      cout << "\n";
      cout << "Vida: " << coche1.GetVida() << "\n";
      cout << "Ataque: " << coche1.GetAtaque() << "\n";
      cout << "Velocidad: " << coche1.GetVelocidad() << "\n";
      cout << "\n";
   
      cout << "El segundo coche tiene las siguientes características:";
      cout << "\n";
      cout << "\n";
      cout << "Vida: " << coche2.GetVida() << "\n";
      cout << "Ataque: " << coche2.GetAtaque() << "\n";
      cout << "Velocidad: " << coche2.GetVelocidad() << "\n";
      cout << "\n";
      turno++;
   }
   
   if(coche1.GetVida() <= 0)
      cout << "Has perdido";
   else  
      cout << "Has ganado";
   
   
}
   
