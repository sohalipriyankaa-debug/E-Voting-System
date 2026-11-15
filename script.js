/* E-VOTE 2.0 — educational browser-only simulation */
const DB = {
  users: 'evote_users_v2', candidates: 'evote_candidates_v2', votes: 'evote_votes_v2',
  election: 'evote_election_v2', voterSession: 'evote_session_v2', adminSession: 'evote_admin_session_v2'
};
const defaults = [
 {id:'C1',name:'Arjun Sharma',group:'Unity Student Group',symbol:'🔷',bio:'Focused on student participation, campus activities and communication.'},
 {id:'C2',name:'Priya Reddy',group:'Progress Student Forum',symbol:'🟣',bio:'Focused on academic collaboration, student support and innovation.'},
 {id:'C3',name:'Rahul Verma',group:'Future Leaders Group',symbol:'🟢',bio:'Focused on technology initiatives, campus development and teamwork.'}
];
const read=(key,fallback)=>{try{const v=JSON.parse(localStorage.getItem(key));return v===null?fallback:v}catch{return fallback}};
const write=(key,value)=>localStorage.setItem(key,JSON.stringify(value));
const users=()=>read(DB.users,[]), candidates=()=>read(DB.candidates,defaults), votes=()=>read(DB.votes,[]);
const election=()=>read(DB.election,{status:'open',title:'Student Council Election'});
const esc=s=>String(s??'').replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const currentUser=()=>sessionStorage.getItem(DB.voterSession);
const voter=()=>users().find(u=>u.username===currentUser());
function requireVoter(){if(!voter()) location.href='login.html'}
function logout(){sessionStorage.removeItem(DB.voterSession);sessionStorage.removeItem('evote_pending_candidate');location.href='index.html'}
function adminLogout(){sessionStorage.removeItem(DB.adminSession);location.reload()}
function ensureDefaults(){if(!localStorage.getItem(DB.candidates))write(DB.candidates,defaults);if(!localStorage.getItem(DB.election))write(DB.election,{status:'open',title:'Student Council Election'});}
ensureDefaults();

// Registration
const registerForm=document.getElementById('registerForm');
if(registerForm) registerForm.addEventListener('submit',e=>{
 e.preventDefault(); const name=document.getElementById('fullName').value.trim();
 const username=document.getElementById('newUsername').value.trim().toLowerCase();
 const email=document.getElementById('email').value.trim(); const pass=document.getElementById('newPassword').value;
 const confirm=document.getElementById('confirmPassword').value; const msg=document.getElementById('registerMessage');
 if(!/^[a-z0-9._-]{4,18}$/.test(username)){msg.textContent='Username must be 4–18 characters (letters, numbers, . _ -).';return}
 if(pass.length<8){msg.textContent='Use a password with at least 8 characters.';return}
 if(pass!==confirm){msg.textContent='Passwords do not match.';return}
 if(users().some(u=>u.username===username||u.email.toLowerCase()===email.toLowerCase())){msg.textContent='Username or email is already registered.';return}
 const id='DEMO-'+Math.random().toString(36).slice(2,8).toUpperCase();
 const list=users();list.push({id,name,username,email,password:pass,createdAt:new Date().toISOString()});write(DB.users,list);
 msg.style.color='#16834b';msg.textContent='Registration successful! Your Demo Voter ID is '+id+'. Redirecting to login...';
 setTimeout(()=>location.href='login.html',1300);
});

// Voter login
const loginForm=document.getElementById('loginForm');
if(loginForm){const toggle=document.getElementById('togglePassword');if(toggle)toggle.addEventListener('click',()=>{const p=document.getElementById('password');p.type=p.type==='password'?'text':'password';toggle.textContent=p.type==='password'?'Show':'Hide'});
 loginForm.addEventListener('submit',e=>{e.preventDefault();const username=document.getElementById('voterId').value.trim().toLowerCase();const password=document.getElementById('password').value;const found=users().find(u=>u.username===username&&u.password===password);const msg=document.getElementById('loginMessage');if(!found){msg.textContent='Username or password is incorrect. If you are new, create an account first.';return}sessionStorage.setItem(DB.voterSession,found.username);msg.style.color='#16834b';msg.textContent='Login successful. Opening your dashboard...';setTimeout(()=>location.href='dashboard.html',500)});
}

// Dashboard
const voterDisplay=document.getElementById('voterDisplay');
if(voterDisplay){requireVoter();const u=voter();if(u){voterDisplay.textContent=u.name+' (@'+u.username+')';const done=votes().some(v=>v.voter===u.username);const status=document.getElementById('votingStatus');if(status)status.textContent=done?'Voted':'Not Voted';const desc=document.getElementById('statusDescription');if(desc)desc.textContent=done?'Your demo vote has been recorded':'Your vote is pending';const act=document.getElementById('actionStatus');if(act)act.textContent=done?'Completed':'Pending';const count=document.querySelector('.dashboard-box:nth-child(2) h3');if(count)count.textContent=candidates().length+' Candidates';}}

// Candidate listing and selection
const candidateGrid=document.querySelector('[data-candidate-list]');
if(candidateGrid){requireVoter();const u=voter();const done=u&&votes().some(v=>v.voter===u.username);const status=document.getElementById('alreadyVoted');if(status&&done)status.hidden=false;candidateGrid.innerHTML=candidates().map((c,i)=>`<article class="candidate-card"><div class="candidate-top ${['blue-top','purple-top','green-top'][i%3]}"><div class="candidate-avatar">${esc(c.name.charAt(0).toUpperCase())}</div><span class="candidate-number">${String(i+1).padStart(2,'0')}</span></div><div class="candidate-details"><p class="candidate-label">CANDIDATE ${String(i+1).padStart(2,'0')}</p><h2>${esc(c.name)}</h2><p class="candidate-party">${esc(c.symbol)} ${esc(c.group)}</p><p class="candidate-description">${esc(c.bio)}</p><div class="candidate-divider"></div><p class="candidate-symbol">${esc(c.symbol)}</p><button class="select-candidate" data-candidate="${esc(c.id)}" ${done||election().status!=='open'?'disabled':''}>${done?'Already Voted':election().status!=='open'?'Voting Closed':'Select Candidate →'}</button></div></article>`).join('');candidateGrid.addEventListener('click',e=>{const b=e.target.closest('[data-candidate]');if(!b||b.disabled)return;sessionStorage.setItem('evote_pending_candidate',b.dataset.candidate);location.href='cast-vote.html'});}

// Cast vote
const confirmButton=document.getElementById('confirmVote');
if(confirmButton){requireVoter();const u=voter();const id=sessionStorage.getItem('evote_pending_candidate');const c=candidates().find(x=>x.id===id);const message=document.getElementById('voteMessage');if(!c||!u||votes().some(v=>v.voter===u.username)||election().status!=='open'){message.textContent='This selection is unavailable. Return to the candidate page.';confirmButton.disabled=true}else{document.getElementById('selectedName').textContent=c.name;document.getElementById('selectedParty').textContent=c.group;document.getElementById('selectedAvatar').textContent=c.name.charAt(0).toUpperCase();confirmButton.addEventListener('click',()=>{const latest=votes();if(latest.some(v=>v.voter===u.username)||election().status!=='open'){message.textContent='A vote cannot be submitted. Check your voting status.';return}latest.push({voter:u.username,candidateId:c.id,at:new Date().toISOString()});write(DB.votes,latest);sessionStorage.removeItem('evote_pending_candidate');document.querySelector('.selected-candidate').hidden=true;document.querySelector('.cast-buttons').hidden=true;document.getElementById('successBox').hidden=false;});}}

// Results
const resultsRoot=document.getElementById('candidateResults');
if(resultsRoot){const cs=candidates(),vs=votes(),total=vs.length;const totalEl=document.getElementById('totalVotes');if(totalEl)totalEl.textContent=total;const sorted=cs.map(c=>({...c,count:vs.filter(v=>v.candidateId===c.id).length})).sort((a,b)=>b.count-a.count);const leader=document.getElementById('leadingCandidate');if(leader)leader.textContent=total?(sorted.length&&sorted[0].count===sorted[1]?.count?'Tie':sorted[0]?.name||'--'):'--';const empty=document.getElementById('noVotes');if(empty)empty.hidden=total!==0;resultsRoot.innerHTML=sorted.map(c=>{const pct=total?((c.count/total)*100).toFixed(1):'0.0';return `<div class="result-candidate"><div class="result-candidate-info"><div><h3>${esc(c.name)}</h3><p>${esc(c.group)}</p></div><strong>${c.count} Votes</strong></div><div class="result-track"><div class="result-fill" style="width:${pct}%"></div></div><div class="result-percentage"><span>Vote share</span><strong>${pct}%</strong></div></div>`}).join('');}

// Admin panel — demo credentials are intentionally client-side, not secure
const ADMIN_USER='CivicAdmin'; const ADMIN_PASS='BallotDemo@26';
const adminForm=document.getElementById('adminLoginForm');
function renderAdmin(){const login=document.getElementById('adminLogin'),dash=document.getElementById('adminDashboard');if(!login||!dash)return;login.hidden=true;dash.hidden=false;const cs=candidates(),vs=votes(),us=users();document.getElementById('adminTotalVotes').textContent=vs.length;document.getElementById('adminCandidates').textContent=cs.length;document.getElementById('adminVoted').textContent=vs.length;const status=election();const statusEl=document.getElementById('electionStatus');if(statusEl)statusEl.textContent=status.status.toUpperCase();const body=document.getElementById('adminCandidateRows');body.innerHTML=cs.map(c=>`<tr><td>${esc(c.name)}</td><td>${esc(c.group)}</td><td>${vs.filter(v=>v.candidateId===c.id).length}</td><td><button class="small-action edit-candidate" data-id="${esc(c.id)}">Edit</button> <button class="small-action danger delete-candidate" data-id="${esc(c.id)}">Delete</button></td></tr>`).join('');const voterList=document.getElementById('adminVoterRows');if(voterList)voterList.innerHTML=us.map(u=>`<tr><td>${esc(u.name)}</td><td>${esc(u.username)}</td><td>${vs.some(v=>v.voter===u.username)?'Voted':'Not voted'}</td></tr>`).join('');const dist=document.getElementById('adminVoteDistribution');if(dist)dist.innerHTML=cs.map(c=>{const n=vs.filter(v=>v.candidateId===c.id).length,p=vs.length?(n/vs.length*100).toFixed(1):0;return `<div class="admin-distribution-item"><div class="admin-distribution-info"><strong>${esc(c.name)}</strong><span>${p}% (${n})</span></div><div class="result-track"><div class="result-fill" style="width:${p}%"></div></div></div>`}).join('');const stateLabel=document.getElementById('electionStatusLabel');if(stateLabel)stateLabel.textContent=status.status==='open'?'Election is open':'Election is '+status.status;}
if(adminForm)adminForm.addEventListener('submit',e=>{e.preventDefault();const u=document.getElementById('adminId').value.trim(),p=document.getElementById('adminPassword').value,msg=document.getElementById('adminMessage');if(u===ADMIN_USER&&p===ADMIN_PASS){sessionStorage.setItem(DB.adminSession,'true');renderAdmin()}else msg.textContent='Incorrect admin username or password.'});
if(document.getElementById('adminDashboard')){if(sessionStorage.getItem(DB.adminSession)==='true')renderAdmin();const form=document.getElementById('candidateForm');if(form)form.addEventListener('submit',e=>{e.preventDefault();const id=document.getElementById('candidateId').value;const item={id:id||'C'+Date.now(),name:document.getElementById('candidateName').value.trim(),group:document.getElementById('candidateGroup').value.trim(),symbol:document.getElementById('candidateSymbol').value.trim()||'⭐',bio:document.getElementById('candidateBio').value.trim()};if(!item.name||!item.group)return;let cs=candidates();if(id)cs=cs.map(c=>c.id===id?item:c);else cs.push(item);write(DB.candidates,cs);form.reset();document.getElementById('candidateId').value='';document.getElementById('candidateFormTitle').textContent='Add a Candidate';renderAdmin()});const table=document.getElementById('adminCandidateRows');if(table)table.addEventListener('click',e=>{const edit=e.target.closest('.edit-candidate'),del=e.target.closest('.delete-candidate');if(edit){const c=candidates().find(x=>x.id===edit.dataset.id);if(!c)return;document.getElementById('candidateId').value=c.id;document.getElementById('candidateName').value=c.name;document.getElementById('candidateGroup').value=c.group;document.getElementById('candidateSymbol').value=c.symbol;document.getElementById('candidateBio').value=c.bio;document.getElementById('candidateFormTitle').textContent='Edit Candidate';document.getElementById('candidateForm').scrollIntoView({behavior:'smooth'})}if(del){const id=del.dataset.id;if(votes().some(v=>v.candidateId===id)){alert('This candidate already has votes. Keep the record to preserve result accuracy.');return}if(confirm('Remove this candidate?')){write(DB.candidates,candidates().filter(c=>c.id!==id));renderAdmin()}}});const stateBtn=document.getElementById('toggleElection');if(stateBtn)stateBtn.addEventListener('click',()=>{const s=election();s.status=s.status==='open'?'closed':'open';write(DB.election,s);renderAdmin();stateBtn.textContent=s.status==='open'?'Close Election':'Reopen Election'});const resetBtn=document.getElementById('resetDemo');if(resetBtn)resetBtn.addEventListener('click',()=>{if(confirm('Clear all demo votes? This cannot be undone.')){write(DB.votes,[]);renderAdmin()}});}
