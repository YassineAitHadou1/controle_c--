// Page "Ajouter un utilisateur"

const nom = document.getElementById("nom");
const type = document.getElementById("type");
const maxAmis = document.getElementById("maxAmis");
const zoneMax = document.getElementById("zoneMax");

// La limite d'amis concerne seulement les utilisateurs premium
function afficherZoneMax() {
    const premium = type.value === "premium";
    zoneMax.hidden = !premium;
    maxAmis.disabled = !premium;
}

type.addEventListener("change", afficherZoneMax);
afficherZoneMax();

document.getElementById("formulaire").addEventListener("submit", async function (evenement) {
    evenement.preventDefault();   // ne pas recharger la page

    const ok = await envoyer("/api/utilisateurs", {
        nom: nom.value.trim(),
        type: type.value,
        maxAmis: maxAmis.value
    });

    if (ok) {
        afficherMessage(nom.value.trim() + " a été ajouté", false);
        nom.value = "";
    }
});
