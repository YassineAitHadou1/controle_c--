// Page d'accueil : une carte par utilisateur

async function afficherUtilisateurs() {
    const utilisateurs = await lireUtilisateurs();
    const liste = document.getElementById("liste");

    for (const u of utilisateurs) {
        const carte = document.createElement("a");
        carte.className = "carte";
        carte.href = "profil.html?nom=" + encodeURIComponent(u.nom);

        const nom = document.createElement("h2");
        nom.textContent = u.nom;

        const infos = document.createElement("p");
        infos.textContent = texteType(u) + " · Amis : " + u.amis.length +
            " · Publications : " + u.publications.length;

        carte.append(nom, infos);
        liste.appendChild(carte);
    }
}

afficherUtilisateurs();
