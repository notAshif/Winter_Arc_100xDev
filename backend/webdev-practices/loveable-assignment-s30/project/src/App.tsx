import { useState, type FormEvent } from 'react';

export function App() {
  const [username, setUsername] = useState('');
  const [password, setPassword] = useState('');
  const [showPassword, setShowPassword] = useState(false);
  const [loading, setLoading] = useState(false);
  const [success, setSuccess] = useState(false);
  const [selectedPlan, setSelectedPlan] = useState<string | null>(null);

  const handleSubmit = (e: FormEvent) => {
    e.preventDefault();
    if (!username || !password) return;
    setLoading(true);
    setTimeout(() => {
      setLoading(false);
      setSuccess(true);
    }, 800);
  };

  const handleGetStarted = (planName: string) => {
    setSelectedPlan(planName);
    const pricingSection = document.getElementById('pricing');
    if (pricingSection) {
      pricingSection.scrollIntoView({ behavior: 'smooth' });
    }
  };

  return (
    <div className="page-wrapper">
      <main className="main-container">
        <div className="login-card">
          <header className="login-header">
            <h1>Make tool to gemini</h1>
            <p className="subtitle">or son of lovable</p>
          </header>

          {success ? (
            <div className="success-banner" role="status">
              <span>Successfully logged in! 🎉</span>
            </div>
          ) : (
            <form onSubmit={handleSubmit} className="login-form">
              <div className="input-group">
                <label htmlFor="username">Username</label>
                <div className="input-wrapper">
                  <input
                    id="username"
                    type="text"
                    placeholder="Enter username"
                    value={username}
                    onChange={(e) => setUsername(e.target.value)}
                    required
                  />
                </div>
              </div>

              <div className="input-group">
                <label htmlFor="password">Password</label>
                <div className="input-wrapper has-right-icon">
                  <input
                    id="password"
                    type={showPassword ? 'text' : 'password'}
                    placeholder="Enter password"
                    value={password}
                    onChange={(e) => setPassword(e.target.value)}
                    required
                  />
                  <button
                    type="button"
                    className="toggle-password-btn"
                    onClick={() => setShowPassword(!showPassword)}
                    aria-label={showPassword ? 'Hide password' : 'Show password'}
                  >
                    {showPassword ? (
                      <svg viewBox="0 0 24 24" width="20" height="20" stroke="currentColor" strokeWidth="2" fill="none">
                        <path d="M17.94 17.94A10.07 10.07 0 0 1 12 20c-7 0-11-8-11-8a18.45 18.45 0 0 1 5.06-5.94M9.9 4.24A9.12 9.12 0 0 1 12 4c7 0 11 8 11 8a18.5 18.5 0 0 1-2.16 3.19m-6.72-1.07a3 3 0 1 1-4.24-4.24" />
                        <line x1="1" y1="1" x2="23" y2="23" />
                      </svg>
                    ) : (
                      <svg viewBox="0 0 24 24" width="20" height="20" stroke="currentColor" strokeWidth="2" fill="none">
                        <path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z" />
                        <circle cx="12" cy="12" r="3" />
                      </svg>
                    )}
                  </button>
                </div>
              </div>

              <button type="submit" className="submit-btn" disabled={loading}>
                {loading ? 'Signing in...' : 'Sign In'}
              </button>
            </form>
          )}
        </div>

        <section id="pricing" className="pricing-section">
          <div className="pricing-header">
            <h2>Simple, Transparent Pricing</h2>
            <p>Choose the perfect plan for your needs. Upgrade or downgrade at any time.</p>
            {selectedPlan && (
              <div className="plan-alert" role="status">
                Selected plan: <strong>{selectedPlan}</strong>! Redirecting to checkout...
              </div>
            )}
          </div>

          <div className="pricing-grid">
            <div className="pricing-card">
              <div className="plan-name">Free</div>
              <div className="plan-price">
                <span className="currency">$</span>0<span className="period">/month</span>
              </div>
              <p className="plan-description">Essential features for individuals getting started with tool generation.</p>
              <ul className="plan-features">
                <li>Up to 3 projects</li>
                <li>Basic AI tool generation</li>
                <li>Community support</li>
              </ul>
              <button 
                type="button" 
                className="plan-btn"
                onClick={() => handleGetStarted('Free')}
              >
                Get started
              </button>
            </div>

            <div className="pricing-card featured">
              <div className="popular-badge">Most Popular</div>
              <div className="plan-name">Pro</div>
              <div className="plan-price">
                <span className="currency">$</span>19<span className="period">/month</span>
              </div>
              <p className="plan-description">Advanced features and faster generation for professional creators.</p>
              <ul className="plan-features">
                <li>Unlimited projects</li>
                <li>Priority AI processing</li>
                <li>Advanced code export</li>
                <li>24/7 Priority support</li>
              </ul>
              <button 
                type="button" 
                className="plan-btn featured-btn"
                onClick={() => handleGetStarted('Pro')}
              >
                Get started
              </button>
            </div>

            <div className="pricing-card">
              <div className="plan-name">Team</div>
              <div className="plan-price">
                <span className="currency">$</span>49<span className="period">/month</span>
              </div>
              <p className="plan-description">Collaborative workspace and robust controls for growing teams.</p>
              <ul className="plan-features">
                <li>Everything in Pro</li>
                <li>Team collaboration (up to 5 seats)</li>
                <li>Shared component library</li>
                <li>Dedicated account manager</li>
              </ul>
              <button 
                type="button" 
                className="plan-btn"
                onClick={() => handleGetStarted('Team')}
              >
                Get started
              </button>
            </div>
          </div>
        </section>
      </main>
    </div>
  );
}
