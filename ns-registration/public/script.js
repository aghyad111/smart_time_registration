document.getElementById("registrationForm").addEventListener("submit", async (e) => {
  e.preventDefault();

  const form = e.target;
  const button = form.querySelector(".ns-btn");
  const message = document.getElementById("formMessage");

  message.textContent = "";
  message.className = "ns-message";

  if (!form.checkValidity()) {
    form.reportValidity();
    return;
  }

  const formData = new FormData(form);
  button.disabled = true;
  button.textContent = "Bezig...";

  try {
    const response = await fetch("register.php", {
      method: "POST",
      body: formData,
    });
    const data = await response.json();

    message.textContent = data.message;
    message.classList.add(data.success ? "success" : "error");

    if (data.success) {
      form.reset();
    }
  } catch (err) {
    message.textContent = "Er ging iets mis. Probeer het later opnieuw.";
    message.classList.add("error");
  } finally {
    button.disabled = false;
    button.textContent = "Registreren";
  }
});
