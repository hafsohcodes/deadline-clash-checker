 
// Welcome message when the dashboard loads 
console.log("Deadline Clash Checker is running!"); 
 
// Highlight the selected sidebar menu 
  
const menuLinks = document.querySelectorAll(".sidebar nav a"); 
 
const sectionIds = [ 
    "dashboard", 
    "all", 
    "add", 
    "clashes", 
    "about" 
]; 
 
menuLinks.forEach((link, index) => { 
    link.addEventListener("click", function(event) { 
        event.preventDefault(); 
 
        menuLinks.forEach(item => { 
            item.classList.remove("active"); 
        }); 
 
        this.classList.add("active"); 
 
        const section = document.getElementById(sectionIds[index]); 
 
        if (section) { 
            section.scrollIntoView({ 
                behavior: "smooth" 
            }); 
        } 
    }); 
}); 
 

  
// Add a new deadline 
const deadlineForm = document.getElementById("deadlineForm"); 
 
deadlineForm.addEventListener("submit", function(event) { 
    event.preventDefault(); 
 
    const course = document.getElementById("courseCode").value; 
    const task = document.getElementById("taskDescription").value; 
    const date = document.getElementById("dueDate").value; 
 
    const deadlineList = document.querySelector(".deadlines"); 
 
    const newDeadline = document.createElement("div"); 
    newDeadline.className = "deadline-item"; 
 
    const formattedDate = new Date(date + "T00:00:00") 
        .toLocaleDateString("en-GB", { 
            day: "2-digit", 
            month: "short", 
            year: "numeric" 
        }); 
 
    newDeadline.innerHTML = ` 
        <div> 
            <h3>${course}</h3> 
            <p>${task}</p> 
        </div> 
        <span>${formattedDate}</span> 
    `; 
 
    deadlineList.appendChild(newDeadline); 
    // Save the new deadline in browser storage 
let savedDeadlines = JSON.parse(localStorage.getItem("deadlines")) || []; 
savedDeadlines.push({ 
course: course, 
task: task, 
date: date 
}); 
localStorage.setItem("deadlines", JSON.stringify(savedDeadlines)); 
displayAllDeadlines();
 
    updateSummarycards();
    alert("Deadline added successfully!"); 
 
    deadlineForm.reset(); 
}); 
  
// Automatically update dashboard statistics 
function updateSummaryCards() { 
    const deadlines = document.querySelectorAll(".deadline-item"); 
 
    let upcoming = 0; 
    const dateCounts = {}; 
 
    const today = new Date(); 
    today.setHours(0, 0, 0, 0); 
 
    deadlines.forEach(item => { 
        const dateText = item.querySelector("span").textContent; 
        const deadlineDate = new Date(dateText); 
 
        if (!isNaN(deadlineDate)) { 
            deadlineDate.setHours(0, 0, 0, 0); 
 
            if (deadlineDate >= today) { 
                upcoming++; 
            } 
 
            const dateKey = deadlineDate.toDateString(); 
            dateCounts[dateKey] = (dateCounts[dateKey] || 0) + 1; 
        } 
    }); 
 
    const clashDates = Object.values(dateCounts) 
        .filter(count => count > 1).length; 
 
    const cards = document.querySelectorAll(".card p"); 
 
    cards[0].textContent = deadlines.length; 
    cards[1].textContent = upcoming; 
    cards[2].textContent = clashDates; 
} 
 
// Update statistics when the page loads 
updateSummaryCards(); 
  
// Load saved deadlines when the website opens 
function loadSavedDeadlines() { 
    const savedDeadlines = JSON.parse( 
        localStorage.getItem("deadlines") 
    ) || []; 
 
    const deadlineList = document.querySelector(".deadlines"); 
 
    savedDeadlines.forEach(deadline => { 
        const newDeadline = document.createElement("div"); 
        newDeadline.className = "deadline-item"; 
 
        const formattedDate = new Date(deadline.date + "T00:00:00") 
            .toLocaleDateString("en-GB", { 
                day: "2-digit", 
                month: "short", 
                year: "numeric" 
            }); 
 
        newDeadline.innerHTML = ` 
            <div> 
                <h3>${deadline.course}</h3> 
                <p>${deadline.task}</p> 
            </div> 
            <span>${formattedDate}</span> 
        `; 
 
        deadlineList.appendChild(newDeadline); 
    }); 
 
    updateSummaryCards(); 
} 
 
// Run when the page loads 
loadSavedDeadlines(); 
  
// Detect deadlines that fall on the same date 
const checkClashesBtn = document.getElementById("checkClashesBtn"); 
 
checkClashesBtn.addEventListener("click", function() { 
    const savedDeadlines = JSON.parse( 
        localStorage.getItem("deadlines") 
    ) || []; 
 
    const clashResults = document.getElementById("clashResults"); 
    clashResults.innerHTML = ""; 
 
    const dateGroups = {}; 
 
    savedDeadlines.forEach(deadline => { 
        if (!dateGroups[deadline.date]) { 
            dateGroups[deadline.date] = []; 
        } 
 
        dateGroups[deadline.date].push(deadline); 
    }); 
 
    let clashesFound = 0; 
 
    for (const date in dateGroups) { 
        if (dateGroups[date].length > 1) { 
            clashesFound++; 
 
            const formattedDate = new Date(date + "T00:00:00") 
                .toLocaleDateString("en-GB"); 
 
            const alertBox = document.createElement("div"); 
            alertBox.className = "clash-alert"; 
 
            alertBox.innerHTML = ` 
                <strong>Clash detected: ${formattedDate}</strong> 
                <ul> 
                    ${dateGroups[date].map(deadline => 
                        `<li>${deadline.course} - ${deadline.task}</li>` 
                    ).join("")} 
                </ul> 
            `; 
 
            clashResults.appendChild(alertBox); 
        } 
    } 
 
    if (clashesFound === 0) { 
clashResults.textContent = "No deadline clashes found. Great job!"; 
} 
}); 
 
// Display all deadlines in the table 
function displayAllDeadlines() { 
    const savedDeadlines = JSON.parse( 
        localStorage.getItem("deadlines") 
    ) || []; 
 
    const tableBody = document.getElementById("allDeadlinesTable"); 
 
    tableBody.innerHTML = ""; 
 
    savedDeadlines.forEach(deadline => { 
        const row = document.createElement("tr"); 
 
        const formattedDate = new Date(deadline.date + "T00:00:00") 
            .toLocaleDateString("en-GB", { 
                day: "2-digit", 
                month: "short", 
                year: "numeric" 
            }); 
 
        row.innerHTML = ` 
    <td>${deadline.course}</td> 
    <td>${deadline.task}</td> 
    <td>${formattedDate}</td> 
    <td> 
      <button class="delete-btn">Delete</button>
      <button class="edit-btn">Edit</button>
    </td> 
`; 
 row.querySelector(".delete-btn").addEventListener("click", function() { 
deleteDeadline(deadline.date, deadline.course, deadline.task); 
}); 
row.querySelector(".edit-btn").addEventListener("click", function() { 
 editDeadline(deadline.date, deadline.course, deadline.task); 
}); 
        tableBody.appendChild(row); 
    }); 
} 
 
displayAllDeadlines(); 
 
// Delete a saved deadline 
function deleteDeadline(date, course, task) { 
    const confirmDelete = confirm("Are you sure you want to delete this deadline?"); 
 
    if (!confirmDelete) { 
        return; 
    } 
 
    let savedDeadlines = JSON.parse( 
        localStorage.getItem("deadlines") 
    ) || []; 
 
    const index = savedDeadlines.findIndex(deadline => 
        deadline.date === date && 
        deadline.course === course && 
        deadline.task === task 
    ); 
 
    if (index !== -1) { 
        savedDeadlines.splice(index, 1); 
    } 
 
    localStorage.setItem("deadlines", JSON.stringify(savedDeadlines)); 
 
    displayAllDeadlines(); 
    updateSummaryCards(); 
 
    alert("Deadline deleted successfully!"); 
} 
  
// Edit an existing deadline 
function editDeadline(date, course, task) { 
    let savedDeadlines = JSON.parse( 
        localStorage.getItem("deadlines") 
    ) || []; 
 
    const index = savedDeadlines.findIndex(deadline => 
        deadline.date === date && 
        deadline.course === course && 
        deadline.task === task 
    ); 
 
    if (index === -1) return; 
 
    const newCourse = prompt("Enter the new course code:", course); 
    if (newCourse === null || newCourse.trim() === "") return; 
 
    const newTask = prompt("Enter the new task description:", task); 
    if (newTask === null || newTask.trim() === "") return; 
 
    const newDate = prompt("Enter the new due date (YYYY-MM-DD):", date); 
 
    if (newDate === null || !/^\d{4}-\d{2}-\d{2}$/.test(newDate)) { 
        alert("Please enter a valid date in YYYY-MM-DD format."); 
        return; 
    } 
 
    savedDeadlines[index] = { 
        course: newCourse.trim(), 
        task: newTask.trim(), 
        date: newDate 
    }; 
 
    localStorage.setItem("deadlines", JSON.stringify(savedDeadlines)); 
 
    displayAllDeadlines(); 
    updateSummaryCards(); 
 
    alert("Deadline updated successfully!"); 
} 
 
 
