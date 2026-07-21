//ce programme convertit un objet 3D en un tableau de vertex pour le libultra
#include <iostream>
#include <fstream>//header pour manipuler les fichiers
#include <string>//manipuler les chaines de caractères
#include <stdexcept>//pour la gestion des erreurs
#include <sstream>//on va manipuler les string comme si c'était des entrées sorties
#include <vector>//les vecteurs

//Assurez que les faces de votre obj soit au format f 5/1/1 3/2/1 1/3/1 sinon vous obtiendrez une erreur\n"
//utilisation .\obj model.obj vertexName displayListName game.h width heigth

struct Vec3{//un vertex de 3D
    float x, y, z;
};

struct Vec2{//un vertex de 2D
    float x, y;
};

struct Triangle{//reprsente un triangle
    Vec3 v0, v1, v2;//les 3 vecteurs de vertex
    Vec2 u0, u1, u2;//les 3 vecteurs de textures
    Vec3 norm;//la normale
    int i0, i1, i2;//je dois stoker cette valeur pour le dessin du triangle car je dois fournir ces infos quand je veux dessiner les triangles
};

void convertData(const char* filename, const char* vertexName, const char* shaderName, const char* headerHName, int w, int h){//permet de convertir notre obj en vertex

    std::ifstream file(filename);//on ouvre le fichier
    if(!file){
        std::runtime_error("le programme n'a pas reussi a ouvrir le fichier");
    }

    std::vector<Vec3> vertices;//va contenir les vertex lu
    std::vector<Vec3> normalesVertices;//contient les normales qui seront lu
    std::vector<Vec2> texturesVertices;//contient les vertex 2D pour les textures
    std::vector<Triangle> triangles;//contiendra notre vecteurs de triangles essentiels avant de former le vertex shader
    int id = 0;//pour résoudre un bug

    std::string line;//représente une ligne du fichier qu'on va lire
    while(std::getline(file, line)){//tant qu'on arrive pas à la fin du fichier on continue à lire
        std::stringstream lineStream(line);//convertit line en lineStream
        std::string libele;//nous indique si on lit une face, une normale ou une texture etc.
        lineStream>>libele;//on va écire ce qu'on a lu dans le libele
        
        if(libele == "v"){//il s'agit ici d'un vertex
            Vec3 vertex;//notre vertex qu'on va lire
            lineStream >> vertex.x >> vertex.y >> vertex.z;
            vertices.push_back(vertex);//on ajoute notre nouveau vertex au vertices
        }
        else if(libele  == "vn"){//il s'agit ici d'une normale
            Vec3 vertex;//notre vertex normale qu'on va lire
            lineStream >> vertex.x >> vertex.y >> vertex.z;
            normalesVertices.push_back(vertex);//on ajoute notre nouveau vertex au vertices de normales
        }
        else if(libele == "vt"){//il s'agit de vertex de texture
            Vec2 vertex;//notre vertex de texture
            lineStream >> vertex.x >> vertex.y;//on lit la texture
            texturesVertices.push_back(vertex);//on stocke la texture
        }
        else if(libele == "f"){//on a affaire à une face
            Triangle ter;//le triangle que l'on va constituer
            int i[9];//va contenir les indices des éléments
            char unslash;
            lineStream >> i[0] >> unslash >> i[1] >> unslash >> i[2] >>  i[3] >> unslash >> i[4] >> unslash >> i[5] >> i[6] >> unslash >> i[7] >> unslash >> i[8];//on a tout lu
            ter.v0 = vertices[i[0] - 1];
            ter.v1 = vertices[i[3] - 1];
            ter.v2 = vertices[i[6] - 1];
            ter.u0 = texturesVertices[i[1] - 1];
            ter.u1 = texturesVertices[i[4] - 1];
            ter.u2 = texturesVertices[i[7] - 1];
            ter.norm = normalesVertices[i[2] - 1];
            //on fait -1 car les vecteurs commencent à l'indice 0 tandis que pour le fichier ce dernier commence à l'indice 1
            /*ter.i0 = i[0] - 1;
            ter.i1 = i[3] - 1;
            ter.i2 = i[6] - 1;*/
            ter.i0 = id + 0;
            ter.i1 = id + 1;
            ter.i2 = id + 2;
            id += 3;//pas de 3
            triangles.push_back(ter);
        }
    }
    file.close();//j'arrête maintenant de lire dans mon obj file
    std::ofstream vertexFile(std::string(vertexName)+".c");//on va créer ce fichier et y écrire les vertex
    if(!vertexFile){//si on a eu une erreur on arrête l'execution
        std::runtime_error("On n'a pas pu creer le fichier ou ecrire les vertex");
    }

    std::string header = "#include <ultra64.h>\n#include \"" + std::string(headerHName)+ "\"\n\nstatic Vtx "+ std::string(vertexName)+"[] = {\n";//le debut du fichier
    vertexFile << header;//on écrit le header
    for(auto& ter : triangles){//maintenant on va écrire les vertex
        vertexFile << "\t\t{\t" << ter.v0.x << ",\t" << ter.v0.y << ",\t" << ter.v0.z << ",\t" << 0 << ",\t( " << (uint16_t)(ter.u0.x * w) << " << 6),\t" << "( " << (uint16_t)(ter.u0.y * h) << " << 6),\t" << (int)(ter.norm.x * 127) << ",\t" << (int)(ter.norm.y * 127) << ",\t" << (int)(ter.norm.z * 127) << ",\t" << "255},\n";
        vertexFile << "\t\t{\t" << ter.v1.x << ",\t" << ter.v1.y << ",\t" << ter.v1.z << ",\t" << 0 << ",\t( " << (uint16_t)(ter.u1.x * w) << " << 6),\t" << "( " << (uint16_t)(ter.u1.y * h) << " << 6),\t" << (int)(ter.norm.x * 127) << ",\t" << (int)(ter.norm.y * 127) << ",\t" << (int)(ter.norm.z * 127) << ",\t" << "255},\n";
        vertexFile << "\t\t{\t" << ter.v2.x << ",\t" << ter.v2.y << ",\t" << ter.v2.z << ",\t" << 0 << ",\t( " << (uint16_t)(ter.u2.x * w) << " << 6),\t" << "( " << (uint16_t)(ter.u2.y * h) << " << 6),\t" << (int)(ter.norm.x * 127) << ",\t" << (int)(ter.norm.y * 127) << ",\t" << (int)(ter.norm.z * 127) << ",\t" <<"255},\n";
    }
    //à la fin on doit fermer la parenthèse
    vertexFile << "};\n";
    vertexFile.close();//on ferme ce fichier

    std::ofstream drawFile(std::string(vertexName)+".c", std::ios::app);//on ouvre le même fichier en mode append pour ajouter des données
    if(!drawFile){
        std::runtime_error("Impossible d'ouvrir le fichier pour ecriture");
    }
    header = "\nGfx " + std::string(shaderName) + "_dl[] = {\n";//on affiche encore 
    drawFile << header;
    std:: string vertexSize = std::to_string(vertices.size());//on a besoin du nombre de vertices
    drawFile << "\t\tgsSPVertex(&("<< std::string(vertexName)<<"[0])," << vertexSize <<", 0),\n";//ajoute le vertex au displaylist
    for(auto& ter : triangles){//je parcourt les triangles
        drawFile << "\t\tgsSP1Triangle(" << ter.i0 <<", " << ter.i1 <<", " << ter.i2 << ", " << 0 <<"),\n";//on écrit tous les triangles
    }
    drawFile << "\t\tgsSPEndDisplayList(),\n};";//on ajoute la fin du fichier
    drawFile.close();//on a finit d'écrire dans le fichier
}

int main(int argc, char* argv[]){//va recupérer le nom du fichier

    try{
        std::cout<<"Assurez que les faces de votre obj soit au format f 5/1/1 3/2/1 1/3/1 sinon vous obtiendrez une erreur\n";
        std::cout<<".\\obj model.obj vertexName displayListName game.h width heigth\n";
        if(argc < 7){
            std::cout<<"le nombre d'argument fourni n'est pas suffiant voici le modèle d'utilisation:\n";
            std::cout<<".\\obj model.obj vertexName displayListName game.h width heigth\n";
            return 1;//erreur
        }
        int width, height;
        try{
            width = std::stoi(argv[5]);//on essaie de convertir l'argument numéro 5 en int
            height = std::stoi(argv[6]);//on convertit l'argument 6 en entier
        }
        catch(const std::invalid_argument& converterror){
            std::cerr<<"les arguments  et 6 doivent etre des entiers il s'agit tout simplement des dimensions de la texture\n";
            return 1;//erreur d'execution
        }
        convertData(argv[1], argv[2], argv[3], argv[4], width, height);//on passe en paramètre le fichier et on essaie d'éxécuter la fonction
    }
    catch (const std::exception& e){//affiche une erreur si le programme ne s'est pas bien passé
        std::cerr<<e.what()<<"\n";
        return 1;//return 1 pour dire que non pas pu réaliser le code
    }
    return 0;
}