#include <iostream>
#include <vector>
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<string> generatePossibleNextMoves(string currentState){
        // a legal move changes exaclty one adjacent pair ++ or --
        // ok es cambiar cada dos ++ para que sean --
        // tenemos que recorrer el string y registrar donde estan los pares en un set
        // then we need to save the new solution
        // si los pares ya estan registrados en el set entonces seguimos buscando, solo tenemos que registar el index en el que se empieza a encontrar el par y s iya encontramos la segunda posicion solo tenemos que guardar la primera posicion
        vector<string> res;
        set<int> plus;
        if(currentState.size() < 2) {
            return res;
        }

        for(int i = 0; i < currentState.size() - 1; i++) {
            // tomamos el susbtring de donde estamos a donde llegue
            string currentPos = currentState.substr(i,2); // de donde y que longitud
            if(currentPos == "++") {
                // check if position is already in the set
                auto it = plus.find(i);
                if(it != plus.end()) {
                    continue;
                }
                // if yes move on, else save the position and save the result with the new --
                plus.insert(i);
                // create a copy of the orifinal string
                string temp = currentState;
                temp[i] = '-';
                temp[i+1] = '-';
                res.push_back(temp);
            }
        }
        return res;
    }
};

