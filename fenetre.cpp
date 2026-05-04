#include "fenetre.h"
#include "ui_fenetre.h"
// DEBUG
#include <iostream>
#include <string>

fenetre::fenetre(QWidget *parent) : QMainWindow(parent), ui(new Ui::fenetre)
    {
    ui->setupUi(this);

    // opérations réalisées au début du programme
    secret = new mot();
    // DEBUG
    std::cerr<<"#"<<secret->get_str()<<"#";
    secret->set_visible(false);
    ui->l_lettre->setText(secret->get_str().c_str());

    //ajout connect pushbutton jouer
    connect(ui->pushButton,&QPushButton::clicked, this, &fenetre::mon_action);

    ui->l_image_titre->setPixmap(QPixmap("pendu.jpg"));
    ui->l_image_titre->setScaledContents(true); // pour que l'image s'ajuste automatiquement dans le QLabel
    }

fenetre::~fenetre()
    {
    delete ui;
    }

void fenetre::mon_action()
    {
    char c;
    c = ui->lineEdit->text().toStdString().at(0);
    lettre l(c);
    // DEBUG
    std::cerr<<"#"<<l.get_char(true)<<"#";
    secret->set_visible(l.get_char(), true);
    ui->l_lettre->setText(secret->get_str().c_str());

    // Afficher dans le label la lettre saisie
    ui->l_lettre_saisie->setText(QString("Vous avez saisi la lettre : ") + QChar(c));



    // Inserérer la lettre dans un string pour ensuite pouvoir afficher toute les lettres
    // Convertir le char en string
    std::string str;
    str += c;

    // Vérifier si il y à déjà une première lettre pour mettre une virgule sinon mettre juste la lettre
    lettresSaisie.size() == 0 ? lettresSaisie.append(str) : lettresSaisie.append(", " + str);

    // Afficher toute les lettre saisie
    if (lettresSaisie.size() > 0) {
        ui->l_lettre_historique->setText(QString("Vous avez saisie toutes ces lettres : ") + QString::fromStdString(lettresSaisie));
    }

    //gestion des images
    // code de résultat! afficher(etat) correspond à l'image
    static int nbEssaie = 0;
    if (secret->set_visible(l.get_char(), true) == 0) {
        if (nbEssaie < 6) {
            nbEssaie += 1;
            std::string chemin_fichier = "pendu" + std::to_string(nbEssaie) + ".png";
            ui->l_image_titre->setPixmap(QPixmap(QString::fromStdString(chemin_fichier)));
            if (nbEssaie == 6) {
                ui->l_lettre->setText(QString("Perdue !"));
                ui->pushButton->setEnabled(false);
            }
        }
    }

}
