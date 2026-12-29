// Page de profil : profil.html?nom=Ali

const nom = new URLSearchParams(location.search).get("nom");
const choixAmi = document.getElementById("ami");
const contenu = document.getElementById("contenu");
const date = document.getElementById("date");

async function afficherProfil() {
    const utilisateurs = await lireUtilisateurs();
    const utilisateur = utilisateurs.find(u => u.nom === nom);

    if (!utilisateur) {
        afficherMessage("Utilisateur introuvable", true);
        return;
    }

    document.getElementById("titre").textContent = utilisateur.nom;
    document.getElementById("type").textContent = texteType(utilisateur);
    remplirListe("amis", utilisateur.amis, "Aucun ami");
    remplirListe("publications",
        utilisateur.publications.map(p => p.date + " : " + p.contenu),
        "Aucune publication");

    // On propose seulement les personnes qui ne sont pas encore amies
    choixAmi.innerHTML = "";
    for (const u of utilisateurs) {
        if (u.nom !== nom && !utilisateur.amis.includes(u.nom)) {
            choixAmi.add(new Option(u.nom));
        }
    }

    document.getElementById("profil").hidden = false;
}

document.getElementById("formAmi").addEventListener("submit", async function (evenement) {
    evenement.preventDefault();

    if (await envoyer("/api/amis", { nom: nom, ami: choixAmi.value })) {
        afficherMessage("Ami ajouté", false);
        afficherProfil();
    }
});

document.getElementById("formPublication").addEventListener("submit", async function (evenement) {
    evenement.preventDefault();

    const ok = await envoyer("/api/publications", {
        nom: nom,
        contenu: contenu.value.trim(),
        date: date.value
    });

    if (ok) {
        afficherMessage("Publication ajoutée", false);
        contenu.value = "";
        afficherProfil();
    }
});

// Date du jour au format AAAA-MM-JJ
date.value = new Date().toLocaleDateString("en-CA");
afficherProfil();
