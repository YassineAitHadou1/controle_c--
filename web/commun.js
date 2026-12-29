// Fonctions utilisées par toutes les pages

// Demande la liste des utilisateurs au service C++
async function lireUtilisateurs() {
    const reponse = await fetch("/api/utilisateurs");
    return await reponse.json();
}

// Envoie des données au service C++. Retourne true si tout va bien.
async function envoyer(adresse, donnees) {
    const reponse = await fetch(adresse, {
        method: "POST",
        body: new URLSearchParams(donnees)
    });

    if (!reponse.ok) {
        afficherMessage(await reponse.text(), true);
        return false;
    }
    return true;
}

function afficherMessage(texte, erreur) {
    const message = document.getElementById("message");
    message.textContent = texte;
    message.className = erreur ? "erreur" : "succes";
}

// Texte du type, par exemple : "Premium (max 5 amis)"
function texteType(utilisateur) {
    if (utilisateur.type === "premium") {
        return "Premium (max " + utilisateur.maxAmis + " amis)";
    }
    return "Standard";
}

// Remplit une liste <ul> avec un tableau de textes
function remplirListe(id, textes, texteVide) {
    const liste = document.getElementById(id);
    liste.innerHTML = "";

    if (textes.length === 0) {
        textes = [texteVide];
    }
    for (const texte of textes) {
        const li = document.createElement("li");
        li.textContent = texte;
        liste.appendChild(li);
    }
}
